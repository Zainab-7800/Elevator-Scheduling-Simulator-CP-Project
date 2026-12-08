
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include "io.h"

using namespace std;


int readInt(const char* prompt, int lo, int hi) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= lo && value <= hi) {
            return value;
        }
        if (cin.eof()) {
            cout << "\nInput closed. Exiting.\n";
            exit(0);
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Invalid input. Enter a number from " << lo << " to " << hi << ".\n";
    }
}

bool isValidRequest(int arrival, int from, int to, int numFloors) {
    if (arrival < 0) return false;
    if (from < 1 || from > numFloors) return false;
    if (to < 1 || to > numFloors) return false;
    if (from == to) return false;
    return true;
}

static void fillRequest(Request* r, int id, int arrival, int from, int to) {
    r->id = id;
    r->arrivalTime = arrival;
    r->fromFloor = from;
    r->toFloor = to;
    r->pickupTime = 0;
    r->dropTime = 0;
    r->state = WAITING;
}

int inputManually(Request* reqs, int maxCount, int numFloors) {
    int n = readInt("How many requests? ", 1, maxCount);
    for (int i = 0; i < n; i++) {
        cout << "\n--- Request " << (i + 1) << " ---\n";
        int arrival = readInt("  Arrival time (0 or more): ", 0, 10000);
        int from = readInt("  Pickup floor: ", 1, numFloors);
        int to = readInt("  Destination floor: ", 1, numFloors);
        while (to == from) {
            cout << "  Destination must differ from pickup floor.\n";
            to = readInt("  Destination floor: ", 1, numFloors);
        }
        fillRequest(reqs + i, i + 1, arrival, from, to);
    }
    cout << "\n" << n << " requests stored.\n";
    return n;
}


int loadFromFile(const char* filename, Request* reqs, int maxCount, int* numFloors) {
    ifstream in(filename);
    if (!in) {
        cout << "Could not open file: " << filename << "\n";
        return -1;
    }
    int floors;
    if (!(in >> floors) || floors < 2 || floors > MAX_FLOORS) {
        cout << "First value in the file must be the number of floors (2-" << MAX_FLOORS << ").\n";
        return -1;
    }
    int count = 0, lineNo = 0;
    int arrival, from, to;
    while (in >> arrival >> from >> to) {
        lineNo++;
        if (count >= maxCount) {
            cout << "Maximum of " << maxCount << " requests reached; ignoring the rest.\n";
            break;
        }
        if (!isValidRequest(arrival, from, to, floors)) {
            cout << "Skipping invalid request on data line " << lineNo << ".\n";
            continue;
        }
        fillRequest(reqs + count, count + 1, arrival, from, to);
        count++;
    }
    if (count == 0) {
        cout << "No valid requests found in file.\n";
        return -1;
    }
    *numFloors = floors;
    cout << "Loaded " << count << " requests for a " << floors << "-floor building.\n";
    return count;
}

int loadDemoData(Request* reqs, int* numFloors) {
    const int demo[][3] = {
        { 0, 1, 8 },{ 1, 5, 2 },{ 2, 9, 3 },{ 3, 4, 7 },
        { 5, 8, 1 },{ 6, 2, 6 },{ 8, 7, 10 },{ 9, 3, 5 }
    };
    int n = sizeof(demo) / sizeof(demo[0]);
    *numFloors = 10;
    for (int i = 0; i < n; i++) {
        fillRequest(reqs + i, i + 1, demo[i][0], demo[i][1], demo[i][2]);
    }
    cout << "Loaded " << n << " demo requests (10-floor building).\n";
    return n;
}

void printRequests(const Request* reqs, int n, int numFloors) {
    if (n == 0) {
        cout << "No requests loaded yet.\n";
        return;
    }
    cout << "\nBuilding: " << numFloors << " floors | Requests: " << n << "\n";
    cout << "+----+---------+------+----+\n";
    cout << "| ID | Arrival | From | To |\n";
    cout << "+----+---------+------+----+\n";
    for (const Request* p = reqs; p < reqs + n; p++) {
        cout << "| " << setw(2) << p->id << " | " << setw(7) << p->arrivalTime
            << " | " << setw(4) << p->fromFloor << " | " << setw(2) << p->toFloor << " |\n";
    }
    cout << "+----+---------+------+----+\n";
}
