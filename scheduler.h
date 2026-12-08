#ifndef SCHEDULER_H
#define SCHEDULER_H
#include "types.h"

Result runFCFS(const Request* input, int n, bool verbose);
Result runSCAN(const Request* input, int n, bool verbose);
Result calculateStats(const char* name, const Request* reqs, int n, const Elevator* e);

#endif

