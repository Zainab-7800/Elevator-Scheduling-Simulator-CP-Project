// report.h  --  MEMBER 2: comparison output and saving the report
#ifndef REPORT_H
#define REPORT_H
#include "types.h"

void printComparison(const Result* a, const Result* b);
bool saveReport(const char* filename, const Request* reqs, int n, int numFloors,
    const Result* a, const Result* b);

#endif

