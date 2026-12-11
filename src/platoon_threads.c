/* platoon_threads.c - 3 trucks inside ONE program, one thread per truck
 *
 *   Truck 0 = leader, trucks 1 and 2 = followers.
 *   main() is the monitor and prints the platoon every 0.5 s.
 *   The array message[] plays the role of the wireless link.
 *   (The real network version with DDS is platoon_dds.c.)
 *
 * Build: gcc -Wall -pthread platoon_threads.c -o platoon_threads
 * Run:   ./platoon_threads
 */
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>      /* usleep */
#include "platoon.h"

#define NUM_TRUCKS  3

/* The wireless message a truck sends to the truck behind it. */
typedef struct {
    int    seq;      /* message number, goes up by 1 each time */
    double accel;
} Message;

/* Shared data: used by several threads, so always lock the mutex first. */
Truck   truck[NUM_TRUCKS];
Message message[NUM_TRUCKS];     /* message[i] = last message sent by truck i */
int     connected[NUM_TRUCKS];
double  smallest_gap = 1000.0;
int     running = 1;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

/* Truck i "sends" its message (unless the link is broken). */
static void send_message(int i, double time)
{
    if (link_is_broken(time)) return;
    message[i].seq++;
    message[i].accel = truck[i].accel;
}

/* One cycle of the leader. Called with the lock held. */
static void leader_step(double time)
{
    truck[0].accel = leader_accel(time);
    move_truck(&truck[0]);
    send_message(0, time);
}

/* One cycle of a follower. Called with the lock held. */
static void follower_step(int id, double time, LinkMonitor *link)
{
    Message msg = message[id - 1];

    /* 1. Are the messages from the front truck still coming? */
    connected[id] = link_update(link, msg.seq);

    /* 2. Radar: distance and speed of the truck in front */
    double gap = truck[id - 1].position - truck[id].position;
    double front_speed = truck[id - 1].speed;
    if (gap < smallest_gap) smallest_gap = gap;

    /* 3. Decide and drive */
    truck[id].accel = control(gap, truck[id].speed, front_speed,
                              msg.accel, connected[id]);
    move_truck(&truck[id]);

    /* 4. Send our own message to the truck behind */
    send_message(id, time);
}

/* Every truck thread has the same shape: lock, do one step, unlock, sleep.
 * We sleep WITHOUT the lock, so the other threads can work meanwhile. */
void *truck_thread(void *arg)
{
    int id = *(int *)arg;
    LinkMonitor link = {0, 0};

    pthread_mutex_lock(&lock);
    for (int cycle = 0; running; cycle++) {
        double time = cycle * TIME_STEP;

        if (id == 0) leader_step(time);
        else         follower_step(id, time, &link);

        pthread_mutex_unlock(&lock);
        usleep(100000);                  /* 100 ms */
        pthread_mutex_lock(&lock);
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main(void)
{
    pthread_t thread[NUM_TRUCKS];
    int id[NUM_TRUCKS];

    for (int i = 0; i < NUM_TRUCKS; i++) {
        truck[i].speed = START_SPEED;
        truck[i].position = start_position(i);
        connected[i] = 1;
        id[i] = i;
        pthread_create(&thread[i], NULL, truck_thread, &id[i]);
    }

    /* monitor: lock, print everything from one moment, unlock */
    for (int n = 1; n <= 30; n++) {          /* 30 x 0.5 s = 15 s */
        usleep(500000);
        pthread_mutex_lock(&lock);
        printf("t=%4.1fs  leader %4.1f m/s", n * 0.5, truck[0].speed);
        for (int i = 1; i < NUM_TRUCKS; i++) {
            printf(" | truck%d %4.1f m/s gap %4.1f m %s", i, truck[i].speed,
                   truck[i - 1].position - truck[i].position,
                   connected[i] ? "CACC" : "ACC ");
        }
        printf("\n");
        pthread_mutex_unlock(&lock);
    }

    /* tell all threads to stop and wait for them */
    pthread_mutex_lock(&lock);
    running = 0;
    pthread_mutex_unlock(&lock);
    for (int i = 0; i < NUM_TRUCKS; i++)
        pthread_join(thread[i], NULL);

    printf("Smallest gap: %.1f m (must stay above 3 m)\n", smallest_gap);
    return 0;
}
