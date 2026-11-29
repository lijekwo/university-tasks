#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define PLACES_DIVIDER 5
#define NAME_PARTS 15
#define CONSENT_PERCENT 85
#define FILL_ATTEMPTS 60

char *MAJOR_TITLES[MAJOR_COUNT] = {
    "Информатика и вычислительная техника",
    "Ядерная энергетика и технологии",
    "Информационная безопасность",
    "Фотоника и приборостроение",
    "Физика и астрономия",
    "Электроника и наноэлектроника",
    "Физико-технические науки и технологии",
    "Мехатроника и робототехника",
    "Системный анализ и управление",
    "Биотехнические системы и технологии"
};

int MAJOR_PLACES[MAJOR_COUNT] = {
    93, 92, 72, 49, 108, 26, 40, 43, 27, 22
};

char *SURNAMES_M[NAME_PARTS] = {
    "Иванов", "Сидоров", "Кузнецов", "Волков", "Лебедев",
    "Новиков", "Фёдоров", "Михайлов", "Орлов", "Григорьев",
    "Степанов", "Титов", "Комаров", "Данилов", "Макаров"
};
char *SURNAMES_F[NAME_PARTS] = {
    "Петрова", "Смирнова", "Попова", "Соколова", "Козлова",
    "Морозова", "Васильева", "Захарова", "Беляева", "Ковалёва",
    "Громова", "Белова", "Алексеева", "Тихонова", "Яковлева"
};
char *NAMES_M[NAME_PARTS] = {
    "Александр", "Дмитрий", "Михаил", "Артём", "Никита",
    "Максим", "Егор", "Илья", "Тимофей", "Матвей",
    "Роман", "Владислав", "Кирилл", "Арсений", "Глеб"
};
char *NAMES_F[NAME_PARTS] = {
    "Мария", "Анна", "Елена", "Ольга", "Дарья",
    "Полина", "Софья", "Виктория", "Ксения", "Алина",
    "Екатерина", "Анастасия", "Милана", "Варвара", "Диана"
};
char *PATR_M[NAME_PARTS] = {
    "Сергеевич", "Андреевич", "Игоревич", "Олегович", "Романович",
    "Денисович", "Владимирович", "Кириллович", "Павлович", "Алексеевич",
    "Дмитриевич", "Николаевич", "Викторович", "Евгеньевич", "Матвеевич"
};
char *PATR_F[NAME_PARTS] = {
    "Дмитриевна", "Павловна", "Викторовна", "Николаевна", "Алексеевна",
    "Ильинична", "Артёмовна", "Сергеевна", "Михайловна", "Евгеньевна",
    "Олеговна", "Романовна", "Игоревна", "Денисовна", "Александровна"
};

int randScore(void)
{
    return 75 + rand() % 26;
}

Benefit randBenefit(void)
{
    int r = rand() % 100;
    if (r < 60) return BENEFIT_NONE;
    if (r < 70) return BENEFIT_SPECIAL;
    if (r < 80) return BENEFIT_SEPARATE;
    if (r < 90) return BENEFIT_TARGET;
    return BENEFIT_BVI;
}

void makeName(char *buf)
{
    if (rand() % 2)
        snprintf(buf, NAME_LEN, "%s %s %s",
                 SURNAMES_M[rand() % NAME_PARTS],
                 NAMES_M[rand() % NAME_PARTS],
                 PATR_M[rand() % NAME_PARTS]);
    else
        snprintf(buf, NAME_LEN, "%s %s %s",
                 SURNAMES_F[rand() % NAME_PARTS],
                 NAMES_F[rand() % NAME_PARTS],
                 PATR_F[rand() % NAME_PARTS]);
}

int hasDir(Applicant *a, int d, int n)
{
    for (int k = 0; k < n; k++)
        if (a->dirs[k] == d)
            return 1;
    return 0;
}

void fillRandom(Major *majors, Applicant *people, int *nPeople, int majorCount)
{
    int target[MAJOR_COUNT];
    int cur[MAJOR_COUNT];

    *nPeople = 0;

    for (int i = 0; i < majorCount; i++)
    {
        Major *m = majors + i;
        strncpy(m->title, MAJOR_TITLES[i], NAME_LEN - 1);
        m->title[NAME_LEN - 1] = '\0';
        m->places = MAJOR_PLACES[i] / PLACES_DIVIDER;
        m->count = 0;
        target[i] = 11 + rand() % 89;
        cur[i] = 0;
    }

    for (int d = 0; d < majorCount; d++)
    {
        while (cur[d] < target[d] && *nPeople < MAX_PEOPLE - 1)
        {
            Applicant *a = people + *nPeople;

            makeName(a->name);
            a->rus = randScore();
            a->math = randScore();
            a->phys = randScore();
            a->inf = randScore();
            a->bonus = rand() % (MAX_BONUS + 1);
            a->benefit = randBenefit();
            a->consent = (rand() % 100 < CONSENT_PERCENT) ? 1 : 0;
            a->enrolled = -1;
            a->via = VIA_NO;

            a->dirs[0] = d;
            cur[d]++;

            int want = 1 + rand() % MAX_DIRS;
            int added = 1;
            int attempts = 0;

            while (added < want && attempts < FILL_ATTEMPTS)
            {
                int nd = rand() % majorCount;
                attempts++;

                if (cur[nd] >= MAX_APPLICANTS - 4)
                    continue;
                if (hasDir(a, nd, added))
                    continue;

                a->dirs[added] = nd;
                added++;
                cur[nd]++;
            }

            a->nDirs = added;
            (*nPeople)++;
        }
    }
}
