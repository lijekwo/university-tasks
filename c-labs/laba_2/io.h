#ifndef IO_H
#define IO_H

#include "types.h"

void printTable(Major *majors, Stats *stats, int majorCount);
void printApplicants(Major *majors, int majorCount);
int  askRepeat(void);

#endif
