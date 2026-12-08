
#ifndef IO_H
#define IO_H
#include "types.h"

int  readInt(const char* prompt, int lo, int hi);
bool isValidRequest(int arrival, int from, int to, int numFloors);
int  inputManually(Request* reqs, int maxCount, int numFloors);
int  loadFromFile(const char* filename, Request* reqs, int maxCount, int* numFloors);
int  loadDemoData(Request* reqs, int* numFloors);
void printRequests(const Request* reqs, int n, int numFloors);

#endif
