
#include <iostream>
#include <cstdlib>
#include <cstring>
#include "scheduler.h"

using namespace std;

// ---------- helpers ----------

// Copies the requests so each strategy starts from a clean state.
static void copyRequests(const Request* src, Request* dest, int n) {
    for (int i = 0; i < n; i++) {
        *(dest + i) = *(src + i);
        (dest + i)->pickupTime = 0;
        (dest + i)->dropTime = 0;
        (dest + i)->state = WAITING;
    }
}

// Stable insertion sort by arrival time.
static void sortByArrival(Request* reqs, int n) {
    for (int i = 1; i < n; i++) {
        Request key = reqs[i];
        int j = i - 1;
        while (j >= 0 && reqs[j].arrivalTime > key.arrivalTime) {
            reqs[j + 1] = reqs[j];
            j--;
        }
        reqs[j + 1] = key;
    }
}

// Moves the elevator to a floor and updates distance and time.
static void moveTo(Elevator* e, int floor) {
    int dist = abs(e->currentFloor - floor);
    e->totalDistance += dist;
    e->time += dist * MOVE_TIME;
    e->currentFloor = floor;
}

static void logEvent(bool verbose, const Elevator* e, const char* what, int id) {
    if (verbose) {
        cout << "  [t=" << e->time << "] floor " << e->currentFloor
            << ": " << what << " R" << id << "\n";
    }
}

// The floor the elevator must visit for this request right now.
// Onboard -> destination. Waiting and already arrived -> pickup floor. Otherwise 0.
static int targetFloor(const Request* p, int time) {
    if (p->state == ONBOARD) return p->toFloor;
    if (p->state == WAITING && p->arrivalTime <= time) return p->fromFloor;
    return 0;
}

// Is there any stop strictly ahead of the elevator in direction dir?
static bool anyTargetInDirection(const Request* reqs, int n, int cur, int dir, int time) {
    for (const Request* p = reqs; p < reqs + n; p++) {
        int t = targetFloor(p, time);
        if (t == 0) continue;
        if (dir == 1 && t > cur) return true;
        if (dir == -1 && t < cur) return true;
    }
    return false;
}

// ---------- Strategy 1: First Come First Served ----------
Result runFCFS(const Request* input, int n, bool verbose) {
    Request work[MAX_REQUESTS];
    copyRequests(input, work, n);
    sortByArrival(work, n);

    Elevator e = { START_FLOOR, 1, 0, 0, 0 };

    for (Request* p = work; p < work + n; p++) {
        if (e.time < p->arrivalTime) {
            e.time = p->arrivalTime;          // elevator idles until the call
        }
        moveTo(&e, p->fromFloor);
        p->pickupTime = e.time;
        p->state = ONBOARD;
        logEvent(verbose, &e, "picked up", p->id);
        e.time += STOP_TIME;

        moveTo(&e, p->toFloor);
        p->dropTime = e.time;
        p->state = DONE;
        logEvent(verbose, &e, "dropped off", p->id);
        e.time += STOP_TIME;
    }
    return calculateStats("FCFS", work, n, &e);
}

// ---------- Strategy 2: SCAN (sweep in one direction, reverse at last stop) ----------
Result runSCAN(const Request* input, int n, bool verbose) {
    Request work[MAX_REQUESTS];
    copyRequests(input, work, n);

    Elevator e = { START_FLOOR, 1, 0, 0, 0 };
    int doneCount = 0;

    while (doneCount < n) {
        bool stopped = false;

        // 1. Drop off passengers whose destination is this floor
        for (Request* p = work; p < work + n; p++) {
            if (p->state == ONBOARD && p->toFloor == e.currentFloor) {
                p->state = DONE;
                p->dropTime = e.time;
                e.load--;
                doneCount++;
                stopped = true;
                logEvent(verbose, &e, "dropped off", p->id);
            }
        }
        // 2. Pick up waiting passengers on this floor (if there is room)
        for (Request* p = work; p < work + n; p++) {
            if (p->state == WAITING && p->arrivalTime <= e.time &&
                p->fromFloor == e.currentFloor && e.load < CAPACITY) {
                p->state = ONBOARD;
                p->pickupTime = e.time;
                e.load++;
                stopped = true;
                logEvent(verbose, &e, "picked up", p->id);
            }
        }
        if (stopped) {
            e.time += STOP_TIME;
            continue;     // re-check this floor (someone may have arrived meanwhile)
        }

        // 3. Decide direction
        if (!anyTargetInDirection(work, n, e.currentFloor, e.direction, e.time)) {
            if (anyTargetInDirection(work, n, e.currentFloor, -e.direction, e.time)) {
                e.direction = -e.direction;       // reverse at the last pending stop
            }
            else {
                // Nothing to do right now: idle until the next passenger arrives
                int next = -1;
                for (const Request* p = work; p < work + n; p++) {
                    if (p->state == WAITING && p->arrivalTime > e.time) {
                        if (next == -1 || p->arrivalTime < next) next = p->arrivalTime;
                    }
                }
                if (next == -1) break;            // safety: should not happen
                e.time = next;
                continue;
            }
        }

        // 4. Move one floor in the current direction
        e.currentFloor += e.direction;
        e.totalDistance++;
        e.time += MOVE_TIME;
    }
    return calculateStats("SCAN", work, n, &e);
}

// ---------- Statistics ----------
Result calculateStats(const char* name, const Request* reqs, int n, const Elevator* e) {
    Result r;
    strncpy(r.name, name, sizeof(r.name) - 1);
    r.name[sizeof(r.name) - 1] = '\0';
    r.totalDistance = e->totalDistance;
    r.totalTime = e->time;
    r.served = 0;
    r.maxWait = 0;

    long totalWait = 0, totalTrip = 0;
    for (const Request* p = reqs; p < reqs + n; p++) {
        if (p->state != DONE) continue;
        int wait = p->pickupTime - p->arrivalTime;
        int trip = p->dropTime - p->arrivalTime;
        totalWait += wait;
        totalTrip += trip;
        if (wait > r.maxWait) r.maxWait = wait;
        r.served++;
    }
    r.avgWait = r.served ? (double)totalWait / r.served : 0.0;
    r.avgTrip = r.served ? (double)totalTrip / r.served : 0.0;
    return r;
}

