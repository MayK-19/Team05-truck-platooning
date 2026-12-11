/* platoon.h
 * The truck logic. There are NO threads and NO network code in this file.
 * All three programs (Pthreads, OpenMP, DDS) use these same functions.
 *
 * Parts:  1. settings   2. truck and driving   3. lost-message check
 *         4. test scenario (same in every program)
 */
#ifndef PLATOON_H
#define PLATOON_H

/* ---------- 1. Settings ---------- */

#define TIME_STEP       0.1   /* one cycle = 0.1 s (100 ms)              */
#define STOP_DISTANCE   5.0   /* distance we keep when standing [m]      */
#define TIME_GAP_CACC   0.8   /* time gap with messages [s]              */
#define TIME_GAP_ACC    1.6   /* time gap with radar only [s]            */
#define MAX_ACCEL       2.0   /* [m/s^2]                                 */
#define MAX_BRAKE      -6.0   /* [m/s^2]                                 */
#define TIMEOUT_CYCLES  3     /* 3 cycles without a message = 300 ms     */

/* ---------- 2. Truck and driving ---------- */

typedef struct {
    double position;   /* [m]     */
    double speed;      /* [m/s]   */
    double accel;      /* [m/s^2] */
} Truck;

/* The faster we drive, the more distance we need. */
static inline double desired_gap(double speed, int connected)
{
    double time_gap = connected ? TIME_GAP_CACC : TIME_GAP_ACC;
    return STOP_DISTANCE + time_gap * speed;
}

/* Decide how much a follower should accelerate or brake. */
static inline double control(double gap, double my_speed, double front_speed,
                             double front_accel, int connected)
{
    double gap_error  = gap - desired_gap(my_speed, connected);
    double speed_diff = front_speed - my_speed;

    double accel = 0.2 * gap_error + 0.8 * speed_diff;

    /* With messages we also know when the front truck starts braking. */
    if (connected)
        accel += 0.5 * front_accel;

    if (accel > MAX_ACCEL) accel = MAX_ACCEL;
    if (accel < MAX_BRAKE) accel = MAX_BRAKE;
    return accel;
}

/* Update speed and position after one time step. */
static inline void move_truck(Truck *t)
{
    t->speed += t->accel * TIME_STEP;
    if (t->speed < 0) t->speed = 0;       /* trucks do not drive backwards */
    t->position += t->speed * TIME_STEP;
}

/* ---------- 3. Lost-message check (requirements R6 and R7) ---------- */

typedef struct {
    int last_seq;      /* number of the newest message so far        */
    int missed;        /* cycles in a row without a NEW message      */
} LinkMonitor;

/* Call once per cycle with the newest message number we know.
 * Returns 1 = messages are fine (CACC), 0 = messages are lost (ACC).
 * An old or repeated number is not higher than last_seq, so it does not count. */
static inline int link_update(LinkMonitor *m, int newest_seq)
{
    if (newest_seq > m->last_seq) {
        m->last_seq = newest_seq;
        m->missed = 0;
    } else {
        m->missed++;
    }
    return m->missed < TIMEOUT_CYCLES;
}

/* ---------- 4. Test scenario ---------- */
/* Start: all trucks drive 20 m/s (72 km/h) at the correct distance.
 * From 4 s to 7 s the wireless link is broken.
 * From 5 s to 7 s the leader brakes. */

#define START_SPEED  20.0

static inline double start_position(int truck_id)
{
    return -truck_id * desired_gap(START_SPEED, 1);
}

static inline int link_is_broken(double time)
{
    return time >= 4.0 && time < 7.0;
}

static inline double leader_accel(double time)
{
    return (time >= 5.0 && time < 7.0) ? -3.0 : 0.0;
}

#endif
