/* platoon_threads.c - 3 trucks, one thread per truck
 *
 *   Truck 0 = leader, trucks 1 and 2 = followers.
 *   main() is the monitor and prints the platoon every 0.5 s.
 *   From 4 s to 7 s the wireless link is broken.
 *   From 5 s to 7 s the leader brakes.
 *
 * Build: gcc -Wall -pthread platoon_threads.c -o platoon_threads
 * Run:   ./platoon_threads
 */
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>      /* usleep */
#include "platoon.h"

#define NUM_TRUCKS      3
#define TIMEOUT_CYCLES  3     /* 3 cycles without a message = 300 ms */

/* The wireless message a truck sends to the truck behind it. */
typedef struct {
    int    seq;      /* message number, goes up by 1 each time */
    double accel;
} Message;

/* Shared data: used by several threads, so always lock the mutex first. */
Truck   truck[NUM_TRUCKS];
Message message[NUM_TRUCKS];
int     connected[NUM_TRUCKS];
double  smallest_gap = 1000.0;
int     running = 1;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *leader_thread(void *arg)
{
    int cycle = 0;
    (void)arg;                       /* the leader needs no argument */

    pthread_mutex_lock(&lock);
    while (running) {
        double time = cycle * TIME_STEP;

        truck[0].accel = (time >= 5.0 && time < 7.0) ? -3.0 : 0.0;
        move_truck(&truck[0]);

        /* send a message, unless the link is broken */
        if (!(time >= 4.0 && time < 7.0)) {
            message[0].seq++;
            message[0].accel = truck[0].accel;
        }
        pthread_mutex_unlock(&lock);

        usleep(100000);              /* wait 100 ms without holding the lock */
        cycle++;
        pthread_mutex_lock(&lock);
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

void *follower_thread(void *arg)
{
    int id = *(int *)arg;            /* 1 or 2 */
    int last_seq = 0;
    int missed = 0;                  /* cycles without a new message */
    int cycle = 0;

    pthread_mutex_lock(&lock);
    while (running) {
        double time = cycle * TIME_STEP;
        Message msg = message[id - 1];

        /* 1. Is there a NEW message? Old or repeated numbers do not count. */
        if (msg.seq > last_seq) {
            last_seq = msg.seq;
            missed = 0;
        } else {
            missed++;
        }
        connected[id] = (missed < TIMEOUT_CYCLES);

        /* 2. Radar: distance and speed of the truck in front */
        double gap = truck[id - 1].position - truck[id].position;
        double front_speed = truck[id - 1].speed;
        if (gap < smallest_gap) smallest_gap = gap;

        /* 3. Decide and drive */
        truck[id].accel = control(gap, truck[id].speed, front_speed,
                                  msg.accel, connected[id]);
        move_truck(&truck[id]);

        /* 4. Send our own message to the truck behind */
        if (!(time >= 4.0 && time < 7.0)) {
            message[id].seq++;
            message[id].accel = truck[id].accel;
        }
        pthread_mutex_unlock(&lock);

        usleep(100000);
        cycle++;
        pthread_mutex_lock(&lock);
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main(void)
{
    pthread_t thread[NUM_TRUCKS];
    int id[NUM_TRUCKS];

    /* start: all trucks drive 20 m/s (72 km/h) at the correct distance */
    for (int i = 0; i < NUM_TRUCKS; i++) {
        truck[i].speed = 20.0;
        truck[i].position = -i * desired_gap(20.0, 1);
        connected[i] = 1;
    }

    pthread_create(&thread[0], NULL, leader_thread, NULL);
    for (int i = 1; i < NUM_TRUCKS; i++) {
        id[i] = i;
        pthread_create(&thread[i], NULL, follower_thread, &id[i]);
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
