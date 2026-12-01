/* platoon_openmp.c  --  DRAFT v0.1 (OpenMP experiment)
 * N independent follower trucks, same update step, sequential vs. OpenMP.
 * Data-parallel loop + reduction(min) for the smallest gap.
 * Build: gcc -O2 -Wall -fopenmp platoon_openmp.c -o platoon_openmp -lm
 * Run:   OMP_NUM_THREADS=4 ./platoon_openmp
 */
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct { double gap, v, vp; } truck_t;

static inline void step(truck_t *t, double dt) {
    double e = t->gap - (5.0 + 0.8 * t->v);
    double a = 0.2 * e + 0.8 * (t->vp - t->v);
    if (a < -6.0) a = -6.0;
    if (a >  2.0) a =  2.0;
    t->v   += a * dt;
    t->gap += (t->vp - t->v) * dt;
}

static double run_seq(truck_t *T, int n, int steps) {
    double mn = 1e9;
    for (int s = 0; s < steps; s++)
        for (int i = 0; i < n; i++) { step(&T[i], 0.02); if (T[i].gap < mn) mn = T[i].gap; }
    return mn;
}
static double run_omp(truck_t *T, int n, int steps) {
    double mn = 1e9;
    for (int s = 0; s < steps; s++) {
        #pragma omp parallel for reduction(min:mn) schedule(static)
        for (int i = 0; i < n; i++) { step(&T[i], 0.02); if (T[i].gap < mn) mn = T[i].gap; }
    }
    return mn;
}
static void init(truck_t *T, int n) {
    for (int i = 0; i < n; i++) { T[i].gap = 15 + (i % 10); T[i].v = 20; T[i].vp = 18 + (i % 5); }
}

int main(void) {
    const int n = 200000, steps = 500;
    truck_t *A = malloc(n * sizeof *A), *B = malloc(n * sizeof *B);
    init(A, n); init(B, n);
    double t0 = omp_get_wtime(); double m1 = run_seq(A, n, steps);
    double t1 = omp_get_wtime(); double m2 = run_omp(B, n, steps);
    double t2 = omp_get_wtime();
    printf("threads=%d  seq: %.3fs min_gap=%.4f | omp: %.3fs min_gap=%.4f | speedup=%.2f | results %s\n",
           omp_get_max_threads(), t1 - t0, m1, t2 - t1, m2, (t1 - t0) / (t2 - t1),
           (m1 == m2) ? "identical" : "DIFFER");
    free(A); free(B); return 0;
}
