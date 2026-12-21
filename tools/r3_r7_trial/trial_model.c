/* trial_model.c - trial run of the R3, R4, R6 and R7 test cases (issue #30)
 *
 * Uses the UNCHANGED truck logic of the DDS prototype (platoon.h, commit a1b2e25).
 * The trucks run one after the other in one program, without threads or network,
 * so every run gives the same result. All trucks read the state of the previous
 * cycle, and the gap is calculated for all trucks at the same moment.
 * This is a trial of the test cases, not a test of the final product.
 */
#include <math.h>
#include <stdio.h>
#include "platoon.h"

#define MAX_TRUCKS 5
#define CYCLES     900            /* 90 s */
#define TOLERANCE  0.5            /* proposed gap tolerance [m] */

typedef struct {
    int    trucks;
    double speed;                 /* start speed [m/s]                          */
    int    start_cacc;            /* 1 = start at the CACC gap, 0 = the ACC gap */
    double extra_gap;             /* added to every start gap [m]               */
    double brake, brake_from, brake_to;     /* leader                           */
    double loss_from, loss_to;    /* no messages are delivered in this time     */
    int    loss_link;             /* receiving truck, 0 = all followers         */
} Scenario;

typedef struct {
    double min_gap;
    int    min_truck;
    double last_error;            /* largest |gap - target| in the last cycle   */
    double settled_at;            /* from here on every |error| <= TOLERANCE    */
} Result;

static Result run(Scenario s)
{
    Truck t[MAX_TRUCKS], old[MAX_TRUCKS];
    LinkMonitor link[MAX_TRUCKS] = {{0, 0}};
    int seq[MAX_TRUCKS] = {0};
    double heard[MAX_TRUCKS] = {0};
    Result r = {1e9, 0, 0, 0};

    for (int i = 0; i < s.trucks; i++) {
        t[i].speed = s.speed;
        t[i].accel = 0;
        t[i].position = -i * (desired_gap(s.speed, s.start_cacc) + s.extra_gap);
    }
    for (int c = 0; c < CYCLES; c++) {
        double time = c * TIME_STEP;
        for (int i = 0; i < s.trucks; i++) old[i] = t[i];
        r.last_error = 0;

        t[0].accel = (time >= s.brake_from && time < s.brake_to) ? s.brake : 0;
        move_truck(&t[0]);
        for (int i = 1; i < s.trucks; i++) {
            int lost = time >= s.loss_from && time < s.loss_to
                       && (s.loss_link == 0 || s.loss_link == i);
            if (!lost) { seq[i] = c + 1; heard[i] = old[i - 1].accel; }
            int cacc = link_update(&link[i], seq[i]);
            double gap = old[i - 1].position - old[i].position;
            t[i].accel = control(gap, old[i].speed, old[i - 1].speed, heard[i], cacc);
            move_truck(&t[i]);

            double error = fabs(gap - desired_gap(old[i].speed, cacc));
            if (gap < r.min_gap) { r.min_gap = gap; r.min_truck = i; }
            if (error > r.last_error) r.last_error = error;
        }
        if (r.last_error > TOLERANCE) r.settled_at = time + TIME_STEP;
    }
    return r;
}

static int failed = 0;
static void verdict(const char *id, int ok, const char *text)
{
    printf("%-9s %-4s %s\n", id, ok ? "pass" : "FAIL", text);
    if (!ok) failed++;
}

int main(void)
{
    char text[200];
    const double never = 1e9;

    /* --- TC-R3-1: target gap --- */
    int ok = fabs(desired_gap(10, 1) - 13) < 1e-9 && fabs(desired_gap(20, 1) - 21) < 1e-9
          && fabs(desired_gap(10, 0) - 21) < 1e-9 && fabs(desired_gap(20, 0) - 37) < 1e-9
          && fabs(desired_gap(0, 1) - 5) < 1e-9 && fabs(desired_gap(0, 0) - 5) < 1e-9;
    verdict("TC-R3-1", ok, "target gap at 0, 10 and 20 m/s");

    /* --- TC-R3-2: settling from a start gap that is 5 m too large --- */
    for (int cacc = 1; cacc >= 0; cacc--)
        for (double v = 10; v <= 20; v += 10)
            for (int n = 2; n <= 5; n++) {
                Scenario s = {n, v, cacc, 5, 0, never, never, cacc ? never : 0, never, 0};
                Result r = run(s);
                snprintf(text, sizeof text, "%s %2.0f m/s %d trucks: within %.1f m after %4.1f s, error at 90 s %.3f m",
                         cacc ? "CACC" : "ACC ", v, n, TOLERANCE, r.settled_at, r.last_error);
                verdict("TC-R3-2", r.last_error <= TOLERANCE, text);
            }

    /* --- TC-R4: smallest gap, worst number of trucks 2..5 for each start speed --- */
    struct { const char *id, *name; double brake, from, to, l0, l1; int link; } d[] = {
        {"TC-R4-1", "S1 constant speed",                       0, never, never, never, never, 0},
        {"TC-R4-1", "S2 leader -3 m/s2 for 2 s",              -3, 5, 7,         never, never, 0},
        {"TC-R4-1", "S3/S4 messages to T3 lost 5 s to 15 s",   0, never, never, 5, 15, 2},
        {"TC-R4-2", "S8 leader -6 m/s2 to standstill",        -6, 5, never,     never, never, 0},
        {"TC-R4-3", "S8 and all messages lost with the braking", -6, 5, never,  5, never, 0},
        {"TC-R4-3", "S8 and all messages lost 1 s before",    -6, 5, never,     4, never, 0},
    };
    for (unsigned k = 0; k < sizeof d / sizeof d[0]; k++)
        for (double v = 10; v <= 25; v += 5) {
            Result worst = {1e9, 0, 0, 0};
            int worst_n = 0;
            for (int n = 2; n <= 5; n++) {
                Scenario s = {n, v, 1, 0, d[k].brake, d[k].from, d[k].to, d[k].l0, d[k].l1, d[k].link};
                Result r = run(s);
                if (r.min_gap < worst.min_gap - 1e-9) { worst = r; worst_n = n; }
            }
            snprintf(text, sizeof text, "%-44s %2.0f m/s: smallest gap %5.2f m (T%d, %d trucks)",
                     d[k].name, v, worst.min_gap, worst.min_truck + 1, worst_n);
            verdict(d[k].id, worst.min_gap >= 3, text);
        }

    /* --- TC-R6-1: sequence rule in the shared function --- */
    LinkMonitor m = {0, 0};
    int new_ok = link_update(&m, 42) == 1 && m.missed == 0;
    int dup_ok = (link_update(&m, 42), m.last_seq == 42 && m.missed == 1);
    int old_ok = (link_update(&m, 41), m.last_seq == 42 && m.missed == 2);
    int next_ok = link_update(&m, 43) == 1 && m.missed == 0 && m.last_seq == 43;
    verdict("TC-R6-1", new_ok && dup_ok && old_ok && next_ok, "new, repeated, older, next new number");

    /* --- TC-R7-1: border of the 300 ms rule, counted in cycles --- */
    LinkMonitor b = {0, 0};
    link_update(&b, 1);
    int c1 = link_update(&b, 1), c2 = link_update(&b, 1), c3 = link_update(&b, 1);
    int back = link_update(&b, 2);
    verdict("TC-R7-1", c1 && c2 && !c3 && back, "CACC at 100 and 200 ms, ACC at 300 ms, CACC with the next number");

    /* --- TC-R7-2: acceleration from the message is used in CACC only --- */
    verdict("TC-R7-2", fabs(control(37, 20, 20, -6, 0) - control(37, 20, 20, 2, 0)) < 1e-9
                    && fabs(control(21, 20, 20, -2, 1) + 1.0) < 1e-9,
            "ACC ignores the received acceleration, CACC uses it");

    printf("\n%d checks failed\n", failed);
    return failed != 0;
}
