/* platoon_threads.c  --  initial experiment, DRAFT v0.1 (Pthreads)
 * One follower truck behind a simulated predecessor.
 * Threads: world (100 Hz), comm (10 Hz), control (50 Hz), monitor (2 Hz).
 * Shows: shared state under one mutex, periodic threads on CLOCK_MONOTONIC,
 *        communication timeout (300 ms) -> ACC fallback, clean shutdown.
 * Build: gcc -O2 -Wall -pthread platoon_threads.c -o platoon_threads
 * Traceability: REQ-COM-03, REQ-CTL-01/03/04, REQ-TIM-01, REQ-SYN-01
 */
#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>

typedef enum { CACC, ACC } ctrl_mode_t;

typedef struct {
    /* physical truth (written by world thread) */
    double pos_pred, v_pred, a_pred;
    double pos, v, a_cmd;
    /* last received beacon (written by comm thread) */
    double b_v_pred, b_a_pred;
    long   b_rx_ms;          /* receive time on OUR monotonic clock */
    unsigned b_seq;
    /* control state (written by control thread) */
    ctrl_mode_t mode;
    double min_gap;
} platoon_t;

static platoon_t S;
static pthread_mutex_t S_lock = PTHREAD_MUTEX_INITIALIZER;
static atomic_bool stop_flag = false;
static long t0_ms;

static long now_ms(void) {
    struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000L + t.tv_nsec / 1000000L;
}
static double sim_t(void) { return (now_ms() - t0_ms) / 1000.0; }

static void wait_next(struct timespec *t, long period_ns) {
    t->tv_nsec += period_ns;
    while (t->tv_nsec >= 1000000000L) { t->tv_nsec -= 1000000000L; t->tv_sec++; }
    clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, t, NULL);
}

/* ---------- world: integrates both vehicles (stands in for sensors/dynamics) */
static void *world_thread(void *arg) {
    (void)arg; const double dt = 0.01;
    struct timespec nx; clock_gettime(CLOCK_MONOTONIC, &nx);
    while (!atomic_load(&stop_flag)) {
        double t = sim_t();
        pthread_mutex_lock(&S_lock);
        S.a_pred = (t >= 5.0 && t < 6.5) ? -3.0 : 0.0;      /* leader brakes */
        S.v_pred += S.a_pred * dt; if (S.v_pred < 0) S.v_pred = 0;
        S.pos_pred += S.v_pred * dt;
        S.v += S.a_cmd * dt;       if (S.v < 0) S.v = 0;
        S.pos += S.v * dt;
        double gap = S.pos_pred - S.pos;
        if (gap < S.min_gap) S.min_gap = gap;
        pthread_mutex_unlock(&S_lock);
        wait_next(&nx, 10000000L);
    }
    return NULL;
}

/* ---------- comm: receives predecessor beacon at 10 Hz (loss window 4.5-5.5 s) */
static void *comm_thread(void *arg) {
    (void)arg;
    struct timespec nx; clock_gettime(CLOCK_MONOTONIC, &nx);
    while (!atomic_load(&stop_flag)) {
        double t = sim_t();
        bool lost = (t >= 4.5 && t < 5.5);                  /* emulated channel */
        if (!lost) {
            pthread_mutex_lock(&S_lock);
            S.b_v_pred = S.v_pred; S.b_a_pred = S.a_pred;
            S.b_rx_ms = now_ms(); S.b_seq++;
            pthread_mutex_unlock(&S_lock);
        }
        wait_next(&nx, 100000000L);
    }
    return NULL;
}

/* ---------- control: 50 Hz, constant time-gap policy, CACC/ACC */
static void *control_thread(void *arg) {
    (void)arg;
    const double d0 = 5.0, kp = 0.2, kv = 0.8, kff = 0.5;
    struct timespec nx; clock_gettime(CLOCK_MONOTONIC, &nx);
    while (!atomic_load(&stop_flag)) {
        pthread_mutex_lock(&S_lock);
        bool fresh = (now_ms() - S.b_rx_ms) <= 300;          /* REQ-COM-03 */
        S.mode = fresh ? CACC : ACC;                         /* REQ-CTL-03 */
        double h   = (S.mode == CACC) ? 0.8 : 1.6;
        double gap = S.pos_pred - S.pos;                     /* radar (local) */
        double vp  = S.v_pred;                               /* radar rel. speed */
        double e   = gap - (d0 + h * S.v);
        double a   = kp * e + kv * (vp - S.v);
        if (S.mode == CACC) a += kff * S.b_a_pred;           /* feedforward */
        if (a < -6.0) a = -6.0;                              /* REQ-CTL-04 */
        if (a >  2.0) a =  2.0;
        S.a_cmd = a;
        pthread_mutex_unlock(&S_lock);
        wait_next(&nx, 20000000L);
    }
    return NULL;
}

/* ---------- monitor: reads a consistent snapshot (REQ-SYN-01) */
static void *monitor_thread(void *arg) {
    (void)arg;
    struct timespec nx; clock_gettime(CLOCK_MONOTONIC, &nx);
    while (!atomic_load(&stop_flag)) {
        pthread_mutex_lock(&S_lock);
        platoon_t snap = S;                                  /* copy under lock */
        pthread_mutex_unlock(&S_lock);
        printf("t=%4.1fs mode=%s gap=%5.1fm v=%4.1f v_pred=%4.1f a_cmd=%5.2f\n",
               sim_t(), snap.mode == CACC ? "CACC" : "ACC ",
               snap.pos_pred - snap.pos, snap.v, snap.v_pred, snap.a_cmd);
        wait_next(&nx, 500000000L);
    }
    return NULL;
}

int main(void) {
    t0_ms = now_ms();
    S.pos_pred = 21.0; S.v_pred = 20.0; S.pos = 0.0; S.v = 20.0;
    S.b_rx_ms = t0_ms; S.min_gap = 1e9; S.mode = CACC;

    pthread_t th[4];
    pthread_create(&th[0], NULL, world_thread,   NULL);
    pthread_create(&th[1], NULL, comm_thread,    NULL);
    pthread_create(&th[2], NULL, control_thread, NULL);
    pthread_create(&th[3], NULL, monitor_thread, NULL);

    struct timespec run = {8, 0}; nanosleep(&run, NULL);     /* run 8 s */
    atomic_store(&stop_flag, true);
    for (int i = 0; i < 4; i++) pthread_join(th[i], NULL);

    printf("min gap during run: %.2f m (requirement REQ-CTL-02: >= 3 m)\n", S.min_gap);
    return 0;
}
