
#include <iostream>
#include <iomanip>
#include <fstream>
#include "report.h"

using namespace std;

static void writeBar(ostream& out, const char* label, double value, double maxValue) {
    int len = (maxValue > 0) ? (int)(value / maxValue * 40) : 0;
    out << "  " << left << setw(6) << label << "| ";
    for (int i = 0; i < len; i++) out << '#';
    out << " " << (int)value << "\n";
}

// base = first strategy (FCFS), other = second strategy (SCAN)
static void writeChange(ostream& out, const char* metric, double base, double other, const char* otherName) {
    if (base <= 0) return;
    double pct = (base - other) / base * 100.0;
    out << "  ";
    if (pct > 0)      out << otherName << " reduced " << metric << " by " << pct << "%\n";
    else if (pct < 0) out << otherName << " increased " << metric << " by " << -pct << "%\n";
    else              out << "Both strategies have the same " << metric << "\n";
}

static void writeComparison(ostream& out, const Result* a, const Result* b) {
    out << fixed << setprecision(2);
    out << "\n=========== STRATEGY COMPARISON ===========\n";
    out << left << setw(28) << "Metric" << right << setw(10) << a->name << setw(10) << b->name << "\n";
    out << "--------------------------------------------\n";
    out << left << setw(28) << "Total distance (floors)" << right << setw(10) << a->totalDistance << setw(10) << b->totalDistance << "\n";
    out << left << setw(28) << "Total time (units)" << right << setw(10) << a->totalTime << setw(10) << b->totalTime << "\n";
    out << left << setw(28) << "Average wait" << right << setw(10) << a->avgWait << setw(10) << b->avgWait << "\n";
    out << left << setw(28) << "Maximum wait" << right << setw(10) << a->maxWait << setw(10) << b->maxWait << "\n";
    out << left << setw(28) << "Average trip time" << right << setw(10) << a->avgTrip << setw(10) << b->avgTrip << "\n";
    out << left << setw(28) << "Passengers served" << right << setw(10) << a->served << setw(10) << b->served << "\n";

    out << "\nDistance travelled:\n";
    double maxDist = (a->totalDistance > b->totalDistance) ? a->totalDistance : b->totalDistance;
    writeBar(out, a->name, a->totalDistance, maxDist);
    writeBar(out, b->name, b->totalDistance, maxDist);

    out << "\nResult:\n";
    writeChange(out, "travel distance", a->totalDistance, b->totalDistance, b->name);
    writeChange(out, "average waiting time", a->avgWait, b->avgWait, b->name);
    writeChange(out, "average trip time", a->avgTrip, b->avgTrip, b->name);
    out << "============================================\n";
}

void printComparison(const Result* a, const Result* b) {
    writeComparison(cout, a, b);
}

bool saveReport(const char* filename, const Request* reqs, int n, int numFloors,
    const Result* a, const Result* b) {
    ofstream out(filename);
    if (!out) return false;

    out << "ELEVATOR SCHEDULING SIMULATOR - REPORT\n";
    out << "Building floors: " << numFloors << "   Requests: " << n << "\n\n";
    out << "ID  Arrival  From  To\n";
    for (const Request* p = reqs; p < reqs + n; p++) {
        out << setw(2) << p->id << "  " << setw(7) << p->arrivalTime << "  "
            << setw(4) << p->fromFloor << "  " << setw(2) << p->toFloor << "\n";
    }
    writeComparison(out, a, b);
    return true;
}

