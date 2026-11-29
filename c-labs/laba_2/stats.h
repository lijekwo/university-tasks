#ifndef STATS_H
#define STATS_H

#include "types.h"

int  applicantScore(Applicant *a);
void calcAllStats(Major *majors, Applicant *people, int nPeople,
                  Stats *stats, int majorCount);

#endif
