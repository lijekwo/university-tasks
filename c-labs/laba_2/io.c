#include "io.h"
#include <stdio.h>
#include "types.h"
#include "stats.h"

void printTable(Major *majors, Stats *stats, int majorCount)
{
    puts("\nНаправления:");

    for (int i = 0; i < majorCount; i++)
    {
        Major *m = majors + i;
        Stats *s = stats + i;
        printf("%d. %s (абитуриентов: %d, мест: %d = общие %d + особая %d + отдельная %d + целевая %d)\n",
               i + 1, m->title, m->count, m->places,
               s->placesGeneral, s->placesSpec, s->placesSep, s->placesTarget);
    }

    puts("\nОсновные показатели:");
    puts(" № | Мест | Проход | Ср.без льгот | Ср.с льготами | Мин | Макс | Особ | Отдел | Целев | БВИ");
    puts("---+------+--------+--------------+---------------+-----+------+------+-------+-------+----");

    for (int i = 0; i < majorCount; i++)
    {
        Major *m = majors + i;
        Stats *s = stats + i;
        char pass[16];

        if (s->admGeneral > 0)
            sprintf(pass, "%6d", s->passScore);
        else
            sprintf(pass, "   БВИ");

        printf("%2d | %4d | %s | %12.2f | %13.2f | %3d | %4d | %4d | %5d | %5d | %3d\n",
               i + 1, m->places, pass,
               s->avgNoBenefit, s->avgWithBenefit,
               s->minScore, s->maxScore,
               s->cntSpecial, s->cntSeparate, s->cntTarget, s->cntBVI);
    }

    puts("\nЗачислено по категориям (особая / отдельная / целевая / БВИ / общий конкурс):");
    puts(" № | Особая | Отдельная | Целевая | БВИ | Общий");
    puts("---+--------+-----------+---------+-----+------");

    for (int i = 0; i < majorCount; i++)
    {
        Stats *s = stats + i;

        printf("%2d | %6d | %9d | %7d | %3d | %5d\n",
               i + 1, s->admSpec, s->admSep, s->admTarget, s->admBVI, s->admGeneral);
    }

    puts("\nСредний балл по предметам (среди зачисленных):");
    puts(" № | Русский | Математика | Физика | Информатика");
    puts("---+---------+------------+--------+------------");

    for (int i = 0; i < majorCount; i++)
    {
        Stats *s = stats + i;

        printf("%2d | %7.2f | %10.2f | %6.2f | %11.2f\n",
               i + 1, s->avgRus, s->avgMath,
               s->avgPhys, s->avgInf);
    }

    puts("\nПроход - проходной балл общего конкурса (БВИ - все общие места заняты поступающими без экзаменов)");
    puts("Ср.без льгот - средний балл зачисленных по проходному баллу");
    puts("Ср.с льготами - средний балл всех зачисленных (квоты + БВИ + общий конкурс)");
    puts("Особ, Отдел, Целев, БВИ - количество льготников по категориям");
}

void printPadded(const char *s, int width)
{
    int visible = 0;
    const unsigned char *p = (const unsigned char *)s;

    while (*p)
    {
        if ((*p & 0xC0) != 0x80)   
            visible++;
        p++;
    }

    fputs(s, stdout);

    for (int i = visible; i < width; i++)
        putchar(' ');
}

const char *benefitName(Benefit b)
{
    switch (b)
    {
    case BENEFIT_NONE:     return "Нет";
    case BENEFIT_SPECIAL:  return "Особая квота";
    case BENEFIT_SEPARATE: return "Отдельная квота";
    case BENEFIT_TARGET:   return "Целевой прием";
    case BENEFIT_BVI:      return "БВИ";
    default:               return "Неизвестно";
    }
}

const char *viaName(EnrollVia v)
{
    switch (v)
    {
    case VIA_GENERAL: return "Общий";
    case VIA_SPEC:    return "Особая";
    case VIA_SEP:     return "Отдельная";
    case VIA_TARGET:  return "Целевая";
    case VIA_BVI:     return "БВИ";
    default:          return "-";
    }
}

int findPriority(Applicant *a, int majorIdx)
{
    for (int k = 0; k < a->nDirs; k++)
        if (a->dirs[k] == majorIdx)
            return k + 1;
    return 0;
}

void printApplicants(Major *majors, int majorCount)
{
    char line[64];
    int num = 0;
    char extra = 0;

    puts("\nНаправления:");

    for (int i = 0; i < majorCount; i++)
    {
        Major *m = majors + i;
        printf("%d. %s\n", i + 1, m->title);
    }

    printf("\nВведите номер направления (1-%d): ", majorCount);

    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        puts("Ошибка чтения ввода.");
        clearerr(stdin);
        return;
    }

    if (sscanf(line, "%d %c", &num, &extra) != 1)
    {
        puts("Ошибка: нужно ввести число.");
        return;
    }

    if (num < 1 || num > majorCount)
    {
        puts("Ошибка: направления с таким номером нет.");
        return;
    }

    Major *m = majors + (num - 1);

    printf("\n%s\n", m->title);
    puts(" № | ФИО                             | Рус | Мат | Физ | Инф | ИД | Приор | Согл | Льгота          | Сумма | Зачислен");
    puts("---+---------------------------------+-----+-----+-----+-----+----+-------+------+-----------------+-------+---------");

    Applicant **p = m->list;
    Applicant **end = m->list + m->count;

    for (int i = 1; p < end; p++, i++)
    {
        const char *enr = ((*p)->enrolled == num - 1) ? viaName((*p)->via)
                        : ((*p)->enrolled >= 0) ? "иное напр." : "-";

        printf("%2d | ", i);
        printPadded((*p)->name, 33);
        printf(" | %3d | %3d | %3d | %3d | %2d | %5d | %4s | ",
               (*p)->rus, (*p)->math, (*p)->phys, (*p)->inf, (*p)->bonus,
               findPriority(*p, num - 1),
               (*p)->consent ? "да" : "нет");
        printPadded(benefitName((*p)->benefit), 15);
        printf(" | %3d | ", applicantScore(*p));
        printPadded(enr, 10);
        puts("");
    }
}

int askRepeat(void)
{
    char line[64];

    puts("\n1 - показать абитуриентов направления");
    puts("2 - сгенерировать данные заново");
    puts("0 - выход");
    printf("Выбор: ");

    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        puts("Ошибка чтения ввода.");
        clearerr(stdin);
        return 3;
    }

    int choice = -1;
    char extra = 0;

    if (sscanf(line, "%d %c", &choice, &extra) == 1 &&
        choice >= 0 && choice <= 2)
        return choice;

    puts("Неизвестный пункт меню, попробуйте ещё раз.");
    return 3;
}
