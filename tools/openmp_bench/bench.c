/* bench.c - measurements for issue #26 (requirement R11)
 *
 * Uses the truck logic (platoon.h) and the loop of platoon_openmp.c from the
 * tag baseline-sprint1. Two things are different from the baseline program:
 *   - number of trucks and steps can be chosen
 *   - the parallel loop is timed separately, so we know the parallel part p
 *
 * bench time   TRUCKS STEPS REPEATS   prints one CSV line per run
 * bench verify TRUCKS STEPS           compares all trucks after every step
 *
 * Built without -fopenmp the pragmas are ignored: this is the sequential program.
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _OPENMP
#include <omp.h>
#endif
#include "platoon.h"

#ifdef _OPENMP
static const int thread_counts[] = {1, 2, 4, 8};
#else
static const int thread_counts[] = {0};      /* 0 = sequential program */
#endif
#define NUM_COUNTS ((int)(sizeof thread_counts / sizeof thread_counts[0]))

static double now(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

static void start_values(Truck *t, int trucks)
{
    for (int i = 0; i < trucks; i++) {
        t[i].position = -i * 21.0;
        t[i].speed = 18.0 + (i % 5);
        t[i].accel = 0.0;
    }
}

/* One time step, the same loop as in the baseline. */
static void step_all(const Truck *old, Truck *new, int trucks, int threads,
                     double *smallest_gap, double *speed_sum)
{
    double smallest = *smallest_gap, sum = 0.0;
    (void)threads;

    #pragma omp parallel for num_threads(threads) \
            reduction(min:smallest) reduction(+:sum)
    for (int i = 1; i < trucks; i++) {
        double gap = old[i - 1].position - old[i].position;

        new[i] = old[i];
        new[i].accel = control(gap, old[i].speed, old[i - 1].speed,
                               old[i - 1].accel, 1);
        move_truck(&new[i]);

        if (gap < smallest) smallest = gap;
        sum += new[i].speed;
    }
    *smallest_gap = smallest;
    *speed_sum = sum;
}

static void leader_step(const Truck *old, Truck *new)
{
    new[0] = old[0];
    move_truck(&new[0]);
}

static Truck *allocate(int trucks)
{
    Truck *t = calloc((size_t)trucks, sizeof *t);
    if (!t) { perror("calloc"); exit(1); }
    return t;
}

static void time_runs(int trucks, int steps, int repeats)
{
    Truck *a = allocate(trucks), *b = allocate(trucks);

    /* repeat -1 is a warm-up and is not printed. The first thread count
     * changes every repeat, so no count always runs first. */
    for (int r = -1; r < repeats; r++) {
        for (int k = 0; k < NUM_COUNTS; k++) {
            int threads = thread_counts[(k + r + 1) % NUM_COUNTS];
            Truck *old = a, *new = b;
            double smallest = 1000.0, sum = 0.0, loop = 0.0;

            double start = now();
            start_values(old, trucks);
            for (int s = 0; s < steps; s++) {
                leader_step(old, new);
                double t = now();
                step_all(old, new, trucks, threads, &smallest, &sum);
                loop += now() - t;
                Truck *tmp = old; old = new; new = tmp;
            }
            double total = now() - start;

            if (r >= 0)
                printf("%d,%d,%d,%d,%.6f,%.6f,%.10f,%.10f\n", trucks, steps, r + 1,
                       threads, total, loop, smallest, sum / (trucks - 1));
        }
    }
    free(a);
    free(b);
}

/* Runs 1 thread and n threads side by side and compares the bits of every
 * position, speed and acceleration after every step. */
static int verify(int trucks, int steps)
{
    int failed = 0;
    for (int k = 0; k < NUM_COUNTS; k++) {
        int threads = thread_counts[k], bad_steps = 0;
        double g1 = 1000.0, gn = 1000.0, s1 = 0.0, sn = 0.0, max_sum_diff = 0.0;
        Truck *o1 = allocate(trucks), *n1 = allocate(trucks);
        Truck *on = allocate(trucks), *nn = allocate(trucks);
        start_values(o1, trucks);
        start_values(on, trucks);

        for (int s = 0; s < steps; s++) {
            leader_step(o1, n1);
            leader_step(on, nn);
            step_all(o1, n1, trucks, 1, &g1, &s1);
            step_all(on, nn, trucks, threads, &gn, &sn);
            if (memcmp(n1, nn, (size_t)trucks * sizeof(Truck)) != 0) bad_steps++;
            double d = (s1 > sn ? s1 - sn : sn - s1) / (trucks - 1);
            if (d > max_sum_diff) max_sum_diff = d;
            Truck *tmp = o1; o1 = n1; n1 = tmp;
            tmp = on; on = nn; nn = tmp;
        }
        int ok = bad_steps == 0 && g1 == gn;
        printf("threads=%d trucks=%d steps=%d: steps with a different truck state=%d, "
               "smallest gap %s, largest difference of the average speed=%.1e m/s -> %s\n",
               threads, trucks, steps, bad_steps, g1 == gn ? "equal" : "DIFFERENT",
               max_sum_diff, ok ? "PASS" : "FAIL");
        if (!ok) failed = 1;
        free(o1); free(n1); free(on); free(nn);
    }
    return failed;
}

int main(int argc, char **argv)
{
    int is_time = argc == 5 && strcmp(argv[1], "time") == 0;
    int is_verify = argc == 4 && strcmp(argv[1], "verify") == 0;
    int trucks = argc > 2 ? atoi(argv[2]) : 0;
    int steps = argc > 3 ? atoi(argv[3]) : 0;

    if ((!is_time && !is_verify) || trucks < 2 || steps < 1) {
        fprintf(stderr, "usage: bench time TRUCKS STEPS REPEATS | "
                        "bench verify TRUCKS STEPS\n");
        return 2;
    }
    if (is_verify) return verify(trucks, steps);
    time_runs(trucks, steps, atoi(argv[4]));
    return 0;
}
