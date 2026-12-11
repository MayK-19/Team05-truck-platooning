/* platoon_dds.c - ONE truck = ONE program. The trucks talk over DDS.
 *
 * Start one program per truck:   ./platoon_dds 0     (leader)
 *                                ./platoon_dds 1     (follower 1)
 *                                ./platoon_dds 2     (follower 2)
 * or just use run_dds.sh, which starts all of them.
 *
 * Every truck PUBLISHES two topics:
 *    "WirelessMsg"  message to the truck behind (not sent while the link is broken)
 *    "RoadState"    own position and speed (this is what the radar of the
 *                   truck behind would measure)
 * Every follower SUBSCRIBES to both topics and uses only the data of the
 * truck in front (truck_id - 1).
 *
 * There is no manual addressing: DDS finds the other trucks by itself.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "dds/dds.h"
#include "platoon.h"
#include "platoon_msgs.h"

#define TOTAL_CYCLES  150      /* 150 x 0.1 s = 15 s */
#define MAX_SAMPLES   8

/* ---------- small helpers ---------- */

/* Stop with a clear text if a DDS call failed. */
static void check(dds_return_t result, const char *what)
{
    if (result < 0) {
        fprintf(stderr, "DDS error in %s: %s\n", what, dds_strretcode(result));
        exit(1);
    }
}

/* Sleep until the next 100 ms tick. Using an absolute time means the
 * cycle time does not slowly drift (unlike a plain usleep(100000)). */
static void wait_for_next_cycle(struct timespec *next)
{
    next->tv_nsec += 100000000;
    if (next->tv_nsec >= 1000000000) {
        next->tv_nsec -= 1000000000;
        next->tv_sec++;
    }
    clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, next, NULL);
}

/* ---------- main ---------- */

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <truck id>   (0 = leader)\n", argv[0]);
        return 1;
    }
    int id = atoi(argv[1]);
    int is_leader = (id == 0);

    /* --- 1. Set up DDS: participant, topics, writers, readers --- */

    dds_entity_t participant = dds_create_participant(DDS_DOMAIN_DEFAULT, NULL, NULL);
    check(participant, "create participant");

    dds_entity_t msg_topic  = dds_create_topic(participant, &WirelessMsg_desc,
                                               "WirelessMsg", NULL, NULL);
    dds_entity_t road_topic = dds_create_topic(participant, &RoadState_desc,
                                               "RoadState", NULL, NULL);
    check(msg_topic, "create topic WirelessMsg");
    check(road_topic, "create topic RoadState");

    /* Quality of service: "best effort" = do not resend lost data,
     * "keep last 1" = only the newest value matters.
     * Old driving data is useless, and resending it would only add delay. */
    dds_qos_t *qos = dds_create_qos();
    dds_qset_reliability(qos, DDS_RELIABILITY_BEST_EFFORT, 0);
    dds_qset_history(qos, DDS_HISTORY_KEEP_LAST, 1);

    dds_entity_t msg_writer  = dds_create_writer(participant, msg_topic, qos, NULL);
    dds_entity_t road_writer = dds_create_writer(participant, road_topic, qos, NULL);
    dds_entity_t msg_reader  = dds_create_reader(participant, msg_topic, qos, NULL);
    dds_entity_t road_reader = dds_create_reader(participant, road_topic, qos, NULL);
    dds_delete_qos(qos);
    check(msg_writer, "create writer");
    check(road_writer, "create writer");
    check(msg_reader, "create reader");
    check(road_reader, "create reader");

    /* --- 2. Our own truck and what we know about the truck in front --- */

    Truck me = { start_position(id), START_SPEED, 0.0 };
    Truck front = { start_position(id - 1), START_SPEED, 0.0 };   /* last radar values */
    int    front_seq = 0;            /* newest message number from the front truck */
    double front_accel = 0.0;        /* acceleration from that message             */
    LinkMonitor link = {0, 0};
    int    connected = 1;
    int    radar_missed = 0;         /* cycles in a row without new radar data    */
    int    safe_stop = 0;            /* 1 = radar is gone, brake until standing   */
    int    my_seq = 0;
    double smallest_gap = 1000.0;

    /* Buffers that dds_take() fills. */
    void *sample_ptr[MAX_SAMPLES];
    dds_sample_info_t info[MAX_SAMPLES];
    WirelessMsg msg_buf[MAX_SAMPLES];
    RoadState   road_buf[MAX_SAMPLES];

    /* --- 3. Wait until the neighbours are there, so all trucks start together --- */

    if (is_leader) {
        printf("truck 0: waiting for the truck behind...\n");
        dds_publication_matched_status_t matched = {0};
        while (matched.current_count == 0) {
            dds_get_publication_matched_status(road_writer, &matched);
            dds_sleepfor(DDS_MSECS(50));
        }
    } else {
        printf("truck %d: waiting for the truck in front...\n", id);
        int found = 0;
        while (!found) {
            for (int i = 0; i < MAX_SAMPLES; i++) sample_ptr[i] = &road_buf[i];
            int n = dds_read(road_reader, sample_ptr, info, MAX_SAMPLES, MAX_SAMPLES);
            for (int i = 0; i < n; i++)
                if (info[i].valid_data && road_buf[i].truck_id == id - 1) found = 1;
            if (!found) dds_sleepfor(DDS_MSECS(50));
        }
    }

    /* --- 4. The driving loop: one pass = one cycle = 100 ms --- */

    int cycles = is_leader ? TOTAL_CYCLES + 10 : TOTAL_CYCLES;   /* leader runs a bit
                                       longer, so followers do not lose it at the end */
    struct timespec next_tick;
    clock_gettime(CLOCK_MONOTONIC, &next_tick);

    for (int cycle = 0; cycle < cycles; cycle++) {
        double time = cycle * TIME_STEP;

        if (is_leader) {
            me.accel = leader_accel(time);
        } else {
            /* a) take the new wireless messages from the front truck */
            for (int i = 0; i < MAX_SAMPLES; i++) sample_ptr[i] = &msg_buf[i];
            int n = dds_take(msg_reader, sample_ptr, info, MAX_SAMPLES, MAX_SAMPLES);
            for (int i = 0; i < n; i++) {
                if (!info[i].valid_data) continue;
                if (msg_buf[i].truck_id != id - 1) continue;   /* not our front truck */
                if (msg_buf[i].seq > front_seq) {              /* only newer messages */
                    front_seq   = msg_buf[i].seq;
                    front_accel = msg_buf[i].accel;
                }
            }
            connected = link_update(&link, front_seq);

            /* b) "radar": take the newest position and speed of the front truck */
            for (int i = 0; i < MAX_SAMPLES; i++) sample_ptr[i] = &road_buf[i];
            n = dds_take(road_reader, sample_ptr, info, MAX_SAMPLES, MAX_SAMPLES);
            int got_radar = 0;
            for (int i = 0; i < n; i++) {
                if (info[i].valid_data && road_buf[i].truck_id == id - 1) {
                    front.position = road_buf[i].position;
                    front.speed    = road_buf[i].speed;
                    got_radar = 1;
                }
            }
            radar_missed = got_radar ? 0 : radar_missed + 1;
            if (radar_missed >= TIMEOUT_CYCLES) safe_stop = 1;

            /* c) decide */
            double gap = front.position - me.position;
            if (gap < smallest_gap) smallest_gap = gap;
            if (safe_stop)      /* old radar values cannot be trusted: stop the truck */
                me.accel = MAX_BRAKE;
            else
                me.accel = control(gap, me.speed, front.speed, front_accel, connected);
        }

        /* d) drive */
        move_truck(&me);

        /* e) publish: the radar data always, the wireless message only if the link works */
        RoadState road = { id, me.position, me.speed };
        dds_write(road_writer, &road);
        if (!link_is_broken(time)) {
            WirelessMsg msg = { id, ++my_seq, me.accel };
            dds_write(msg_writer, &msg);
        }

        /* f) print every 0.5 s */
        if (cycle % 5 == 0) {
            if (is_leader)
                printf("t=%04.1fs  leader  %4.1f m/s\n", time, me.speed);
            else
                printf("t=%04.1fs  truck%d  %4.1f m/s  gap %4.1f m  %s\n", time, id,
                       me.speed, front.position - me.position,
                       safe_stop ? "STOP" : connected ? "CACC" : "ACC ");
        }

        wait_for_next_cycle(&next_tick);
    }

    if (!is_leader)
        printf("truck %d: smallest gap %.1f m (must stay above 3 m)\n", id, smallest_gap);

    dds_delete(participant);       /* also deletes the topics, writers and readers */
    return 0;
}
