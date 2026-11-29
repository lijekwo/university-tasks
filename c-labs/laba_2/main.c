#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "types.h"
#include "data.h"
#include "stats.h"
#include "io.h"

int main(void)
{
    Major majors[MAJOR_COUNT];
    Applicant people[MAX_PEOPLE];
    Stats stats[MAJOR_COUNT];
    int nPeople = 0;

    srand((unsigned)time(NULL));

    fillRandom(majors, people, &nPeople, MAJOR_COUNT);

    int showTable = 1;

    while (1)
    {
        if (showTable)
        {
            puts("\n=== Статистика приёма по направлениям ===");
            printf("Всего абитуриентов: %d (каждый мог указать до %d направлений)\n",
                   nPeople, MAX_DIRS);
            calcAllStats(majors, people, nPeople, stats, MAJOR_COUNT);
            printTable(majors, stats, MAJOR_COUNT);
        }

        int choice = askRepeat();

        if (choice == 0)
            break;

        if (choice == 1)
        {
            printApplicants(majors, MAJOR_COUNT);
            showTable = 0;
        }
        else if (choice == 2)
        {
            fillRandom(majors, people, &nPeople, MAJOR_COUNT);
            showTable = 1;
        }
        else
        {
            showTable = 0;
        }
    }

    return 0;
}
