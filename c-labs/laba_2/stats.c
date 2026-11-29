#include "stats.h"
#include <stdlib.h>

int applicantScore(Applicant *a)
{
    int best = (a->phys > a->inf) ? a->phys : a->inf;

    return a->rus + a->math + best + a->bonus;
}

int cmpApplicantsDesc(const void *a, const void *b)
{
    int x = applicantScore(*(Applicant **)a);
    int y = applicantScore(*(Applicant **)b);

    return (y > x) - (y < x);
}

int quotaPlaces(int places)
{
    return (places * QUOTA_PERCENT + 99) / 100;
}

void buildLists(Major *majors, Applicant *people, int nPeople, int majorCount)
{
    for (int d = 0; d < majorCount; d++)
        (majors + d)->count = 0;

    Applicant *end = people + nPeople;

    for (Applicant *p = people; p < end; p++)
        for (int k = 0; k < p->nDirs; k++)
        {
            Major *m = majors + p->dirs[k];
            m->list[m->count++] = p;
        }
}

int tryEnroll(Applicant *a,
              int *freeSpec, int *freeSep, int *freeTarget, int *freeGen,
              int quotaStage)
{
    for (int k = 0; k < a->nDirs; k++)
    {
        int d = a->dirs[k];
        int *cell = 0;
        EnrollVia via = VIA_NO;

        if (!quotaStage)
        {
            cell = freeGen + d;
            via = VIA_GENERAL;
        }
        else
        {
            switch (a->benefit)
            {
            case BENEFIT_BVI:      cell = freeGen + d;    via = VIA_BVI;    break;
            case BENEFIT_SPECIAL:  cell = freeSpec + d;   via = VIA_SPEC;   break;
            case BENEFIT_SEPARATE: cell = freeSep + d;    via = VIA_SEP;    break;
            case BENEFIT_TARGET:   cell = freeTarget + d; via = VIA_TARGET; break;
            default: break;
            }
        }

        if (cell && *cell > 0)
        {
            (*cell)--;
            a->enrolled = d;
            a->via = via;
            return 1;
        }
    }
    return 0;
}

void enroll(Major *majors, Applicant *people, int nPeople,
            Stats *stats, int majorCount)
{
    int freeSpec[MAJOR_COUNT], freeSep[MAJOR_COUNT];
    int freeTarget[MAJOR_COUNT], freeGen[MAJOR_COUNT];

    Applicant *stage[MAX_PEOPLE];
    int n;

    for (int d = 0; d < majorCount; d++)
    {
        Stats *s = stats + d;

        s->placesSpec = quotaPlaces((majors + d)->places);
        s->placesSep = quotaPlaces((majors + d)->places);
        s->placesTarget = quotaPlaces((majors + d)->places);
        s->placesGeneral = (majors + d)->places
                         - s->placesSpec - s->placesSep - s->placesTarget;
        if (s->placesGeneral < 0)
            s->placesGeneral = 0;

        freeSpec[d] = s->placesSpec;
        freeSep[d] = s->placesSep;
        freeTarget[d] = s->placesTarget;
        freeGen[d] = s->placesGeneral;
    }

    Applicant *end = people + nPeople;

    for (Applicant *p = people; p < end; p++)
    {
        p->enrolled = -1;
        p->via = VIA_NO;
    }

    n = 0;
    for (Applicant *p = people; p < end; p++)
        if (p->consent && p->benefit != BENEFIT_NONE)
            stage[n++] = p;

    qsort(stage, n, sizeof(Applicant *), cmpApplicantsDesc);

    for (int i = 0; i < n; i++)
        tryEnroll(stage[i], freeSpec, freeSep, freeTarget, freeGen, 1);

    for (int d = 0; d < majorCount; d++)
        freeGen[d] += freeSpec[d] + freeSep[d] + freeTarget[d];

    n = 0;
    for (Applicant *p = people; p < end; p++)
        if (p->consent && p->enrolled < 0)
            stage[n++] = p;

    qsort(stage, n, sizeof(Applicant *), cmpApplicantsDesc);

    for (int i = 0; i < n; i++)
        tryEnroll(stage[i], freeSpec, freeSep, freeTarget, freeGen, 0);
}

Stats calcStats(Major *m, int majorIdx, Stats s)
{
    long sumRus = 0, sumMath = 0, sumPhys = 0, sumInf = 0;
    int minScore = 10000, maxScore = 0;
    long sumGen = 0, sumAll = 0;
    int cntAll = 0;
    int pass = 10000;

    Applicant **end = m->list + m->count;

    for (Applicant **p = m->list; p < end; p++)
    {
        int score = applicantScore(*p);

        if (score < minScore)
            minScore = score;
        if (score > maxScore)
            maxScore = score;

        switch ((*p)->benefit)
        {
        case BENEFIT_SPECIAL:  s.cntSpecial++;  break;
        case BENEFIT_SEPARATE: s.cntSeparate++; break;
        case BENEFIT_TARGET:   s.cntTarget++;   break;
        case BENEFIT_BVI:      s.cntBVI++;      break;
        default: break;
        }

        if ((*p)->enrolled == majorIdx)
        {
            sumAll += score;
            cntAll++;

            sumRus += (*p)->rus;
            sumMath += (*p)->math;
            sumPhys += (*p)->phys;
            sumInf += (*p)->inf;

            switch ((*p)->via)
            {
            case VIA_SPEC:   s.admSpec++;   break;
            case VIA_SEP:    s.admSep++;    break;
            case VIA_TARGET: s.admTarget++; break;
            case VIA_BVI:    s.admBVI++;    break;
            case VIA_GENERAL:
                s.admGeneral++;
                sumGen += score;
                if (score < pass)
                    pass = score;
                break;
            default: break;
            }
        }
    }

    s.minScore = minScore;
    s.maxScore = maxScore;

    if (cntAll > 0)
    {
        s.avgRus = (float)sumRus / cntAll;
        s.avgMath = (float)sumMath / cntAll;
        s.avgPhys = (float)sumPhys / cntAll;
        s.avgInf = (float)sumInf / cntAll;
    }

    if (s.admGeneral > 0)
    {
        s.passScore = pass;
        s.avgNoBenefit = (float)sumGen / s.admGeneral;
    }

    if (cntAll > 0)
        s.avgWithBenefit = (float)sumAll / cntAll;

    return s;
}

void calcAllStats(Major *majors, Applicant *people, int nPeople,
                  Stats *stats, int majorCount)
{
    for (int d = 0; d < majorCount; d++)
        stats[d] = (Stats){0};

    buildLists(majors, people, nPeople, majorCount);
    enroll(majors, people, nPeople, stats, majorCount);

    for (int d = 0; d < majorCount; d++)
        stats[d] = calcStats(majors + d, d, stats[d]);
}
