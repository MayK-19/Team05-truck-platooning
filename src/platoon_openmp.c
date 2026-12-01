/* platoon_openmp.c - speed test with many trucks
 *
 * One very long platoon. Every step, all followers are updated.
 * We run it once with 1 thread and once with several threads and compare.
 *
 * Each truck READS only the old values and WRITES only its own new values,
 * so two threads never write the same data.
 *
 * Build: gcc -Wall -O2 -fopenmp platoon_openmp.c -o platoon_openmp
 * Run:   ./platoon_openmp
 */
#include <omp.h>
#include <stdio.h>
#include "platoon.h"

#define NUM_TRUCKS  100000
#define STEPS       1000

Truck truck_a[NUM_TRUCKS];
Truck truck_b[NUM_TRUCKS];

void simulate(int threads, double *smallest_gap, double *average_speed)
{
    Truck *old = truck_a, *new = truck_b;
    double smallest = 1000.0;
    double speed_sum = 0.0;

    for (int i = 0; i < NUM_TRUCKS; i++) {
        old[i].position = -i * 21.0;
        old[i].speed = 18.0 + (i % 5);       /* different start speeds */
        old[i].accel = 0.0;
    }

    for (int step = 0; step < STEPS; step++) {
        new[0] = old[0];
        move_truck(&new[0]);                 /* leader */
        speed_sum = 0.0;

        /* reduction: every thread has its own copy, combined at the end */
        #pragma omp parallel for num_threads(threads) \
                reduction(min:smallest) reduction(+:speed_sum)
        for (int i = 1; i < NUM_TRUCKS; i++) {
            double gap = old[i - 1].position - old[i].position;

            new[i] = old[i];
            new[i].accel = control(gap, old[i].speed, old[i - 1].speed,
                                   old[i - 1].accel, 1);
            move_truck(&new[i]);

            if (gap < smallest) smallest = gap;
            speed_sum += new[i].speed;
        }
        /* here all threads wait for each other (built-in barrier) */

        Truck *tmp = old; old = new; new = tmp;
    }

    *smallest_gap = smallest;
    *average_speed = speed_sum / (NUM_TRUCKS - 1);
}

int main(void)
{
    int thread_counts[] = {1, 2, 4, 8};
    double time_one_thread = 0.0;

    printf("%d trucks, %d steps\n", NUM_TRUCKS, STEPS);

    for (int i = 0; i < 4; i++) {
        double gap, speed;

        double start = omp_get_wtime();
        simulate(thread_counts[i], &gap, &speed);
        double seconds = omp_get_wtime() - start;

        if (i == 0) time_one_thread = seconds;

        printf("threads=%d  time=%.3f s  speedup=%.2f  "
               "smallest gap=%.4f m  average speed=%.4f m/s\n",
               thread_counts[i], seconds, time_one_thread / seconds, gap, speed);
    }
    return 0;
}
