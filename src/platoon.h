/* platoon.h
 * The basic truck logic. There are no threads in this file.
 * Both programs (Pthreads and OpenMP) use these same functions.
 */
#ifndef PLATOON_H
#define PLATOON_H

#define TIME_STEP       0.1   /* one cycle = 0.1 s (100 ms)              */
#define STOP_DISTANCE   5.0   /* distance we keep when standing [m]      */
#define TIME_GAP_CACC   0.8   /* time gap with messages [s]              */
#define TIME_GAP_ACC    1.6   /* time gap with radar only [s]            */
#define MAX_ACCEL       2.0   /* [m/s^2]                                 */
#define MAX_BRAKE      -6.0   /* [m/s^2]                                 */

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

#endif
