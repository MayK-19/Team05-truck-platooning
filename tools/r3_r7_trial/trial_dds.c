/* trial_dds.c - black-box trial of the R5, R6 and R7 test cases over DDS (issue #30)
 *
 * This program plays the leader T1 for ONE follower process: the unchanged
 * prototype "platoon_dds 1" (commit a1b2e25). It sends good and bad messages
 * and calculates the follower's acceleration from the speed that the follower
 * publishes. In the course terms: an interface test, the controller is not opened.
 *
 * T1 drives 20 m/s all the time. Every message that must be ignored says
 * "-6 m/s2", so a follower that accepts it brakes visibly.
 *
 * sender  good messages plus messages from truck 5 with high numbers
 * repeat  only the last number again          older  only an older number
 * loss    no messages                         steady no fault
 * order   good messages, each followed at once by the same old number
 *
 * Usage: trial_dds <steady|sender|repeat|older|loss|order>
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dds/dds.h"
#include "platoon_msgs.h"

#define FOLLOWER 1
#define PERIOD   0.1
#define SPEED    20.0
#define FROM     2.0              /* faults are sent from 2 s ... */
#define TO       3.5              /* ... to 3.5 s; good messages return after that */
#define END      9.0
#define MAX_REC  2000

static double now(void) { return dds_time() / 1e9; }
static dds_entity_t msg_writer;

static void send_msg(int id, int seq, double accel)
{
    WirelessMsg m = { id, seq, accel };
    if (dds_write(msg_writer, &m) < 0) { fprintf(stderr, "write failed\n"); exit(2); }
}

int main(int argc, char **argv)
{
    const char *mode = argc == 2 ? argv[1] : "";
    int steady = !strcmp(mode, "steady"), sender = !strcmp(mode, "sender");
    int repeat = !strcmp(mode, "repeat"), older = !strcmp(mode, "older");
    int loss = !strcmp(mode, "loss"), order = !strcmp(mode, "order");
    if (!(steady || sender || repeat || older || loss || order)) {
        fprintf(stderr, "Usage: %s <steady|sender|repeat|older|loss|order>\n", argv[0]);
        return 2;
    }

    dds_entity_t p = dds_create_participant(DDS_DOMAIN_DEFAULT, NULL, NULL);
    dds_entity_t mt = dds_create_topic(p, &WirelessMsg_desc, "WirelessMsg", NULL, NULL);
    dds_entity_t rt = dds_create_topic(p, &RoadState_desc, "RoadState", NULL, NULL);
    dds_qos_t *q = dds_create_qos();          /* same QoS as the prototype */
    dds_qset_reliability(q, DDS_RELIABILITY_BEST_EFFORT, 0);
    dds_qset_history(q, DDS_HISTORY_KEEP_LAST, 1);
    msg_writer = dds_create_writer(p, mt, q, NULL);
    dds_entity_t road_writer = dds_create_writer(p, rt, q, NULL);
    dds_entity_t msg_reader  = dds_create_reader(p, mt, q, NULL);
    dds_entity_t road_reader = dds_create_reader(p, rt, q, NULL);
    dds_delete_qos(q);
    if (p < 0 || msg_writer < 0 || road_writer < 0 || msg_reader < 0 || road_reader < 0) {
        fprintf(stderr, "DDS setup failed\n");
        return 2;
    }

    static double at[MAX_REC], accel[MAX_REC], msg_at[MAX_REC];
    int n = 0, n_msg = 0, seq = 0, old_seq = 0, cycle = 0;
    double last_speed = SPEED, start = 0, last_good = 0, first_good_again = 0;
    double next_wait = 0, give_up = now() + 20;

    while (start == 0 || now() < start + END) {
        double t = now();
        void *ptr[1];
        dds_sample_info_t info[1];
        RoadState road;
        WirelessMsg msg;

        /* before the follower starts: stand at the start position */
        if (start == 0 && t >= next_wait) {
            RoadState r = { 0, 0.0, SPEED };
            dds_write(road_writer, &r);
            next_wait = t + 0.02;
            if (t > give_up) { fprintf(stderr, "no follower found\n"); return 2; }
        }

        /* record what the follower publishes */
        ptr[0] = &road;
        if (dds_take(road_reader, ptr, info, 1, 1) > 0 && info[0].valid_data
            && road.truck_id == FOLLOWER && n < MAX_REC) {
            if (start == 0) start = t;        /* the follower's first cycle */
            at[n] = t - start;
            accel[n] = (road.speed - last_speed) / PERIOD;
            last_speed = road.speed;
            n++;
        }
        ptr[0] = &msg;
        if (dds_take(msg_reader, ptr, info, 1, 1) > 0 && info[0].valid_data
            && msg.truck_id == FOLLOWER && start > 0 && n_msg < MAX_REC)
            msg_at[n_msg++] = t - start;

        /* drive T1 and send, in the middle between two follower cycles */
        if (start > 0 && t >= start + cycle * PERIOD + PERIOD / 2) {
            double time = cycle * PERIOD;
            RoadState r = { 0, SPEED * (time + PERIOD), SPEED };
            dds_write(road_writer, &r);
            int fault = !steady && time >= FROM - 1e-6 && time < TO - 1e-6;
            if (!fault || sender || order) {
                send_msg(0, ++seq, 0.0);
                if (!fault && last_good > 0 && time >= TO - 1e-6 && first_good_again == 0)
                    first_good_again = t - start;
                if (time < FROM - 1e-6) { last_good = t - start; old_seq = seq - 5; }
            }
            if (fault && sender) send_msg(5, 100000 + cycle, -6.0);
            if (fault && repeat) send_msg(0, seq, -6.0);
            if (fault && older)  send_msg(0, seq - 5, -6.0);
            if (fault && order)  send_msg(0, old_seq, -6.0);
            cycle++;
        }
        dds_sleepfor(DDS_USECS(500));
    }

    /* evaluation */
    int ok = 1;
    if (steady) {
        double lo = 1e9, hi = 0;
        int count = 0;
        for (int i = 1; i < n; i++) {
            double d = (at[i] - at[i - 1]) * 1000;
            if (d < lo) lo = d;
            if (d > hi) hi = d;
        }
        for (int i = 0; i < n_msg; i++) if (msg_at[i] < 8.95) count++;
        printf("TC-R5-1  RoadState interval %.1f to %.1f ms (%d samples)\n", lo, hi, n);
        ok = count >= 89 && count <= 91;
        printf("TC-R5-1  %s WirelessMsg: %d publications in 90 cycles\n", ok ? "pass" : "FAIL", count);
    } else {
        /* The ACC target at 20 m/s is 16 m larger than the CACC target. The
         * follower therefore brakes with about -3 m/s2 when it changes to ACC. */
        double acc_at = -1, back_at = -1, lowest = 0;
        for (int i = 0; i < n; i++) {
            if (at[i] < FROM) continue;
            if (at[i] < TO && accel[i] < lowest) lowest = accel[i];
            if (acc_at < 0 && accel[i] < -1.5) acc_at = at[i];
            if (acc_at >= 0 && back_at < 0 && at[i] > TO && accel[i] > accel[i - 1] + 1.5) back_at = at[i];
        }
        if (sender || order) {
            ok = acc_at < 0;
            printf("%s %s %s: good messages every cycle; lowest acceleration %.2f m/s2, %s\n",
                   sender ? "TC-R6-2 " : "TC-R6-4 ", ok ? "pass" : "FAIL", mode, lowest,
                   ok ? "stays in CACC" : "leaves CACC");
        } else {
            double d = (acc_at - last_good) * 1000, b = (back_at - first_good_again) * 1000;
            ok = acc_at > 0 && back_at > 0 && d >= 300 && d <= 400 && b >= 0 && b <= 100;
            printf("%s %s %s: ACC %.0f ms after the last valid message, CACC %.0f ms after the next valid one, lowest acceleration %.2f m/s2\n",
                   loss ? "TC-R7-3 " : "TC-R6-3 ", ok ? "pass" : "FAIL", mode, d, b, lowest);
        }
    }
    dds_delete(p);
    return !ok;
}
