#include "file.h"
#include "benchmark.h"
#include "sort.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

int ask_repeat(void)
{
    char line[128];
    char answer, extra;

    while (1)
    {
        puts("Повторить ввод? (y/n):");
        if (fgets(line, sizeof line, stdin) == NULL)
            return 0;

        if (strchr(line, '\n') == NULL && feof(stdin) == 0)
        {
            while (fgets(line, sizeof line, stdin) != NULL && strchr(line, '\n') == NULL)
                continue;
            continue;
        }

        if (sscanf(line, " %c %c", &answer, &extra) == 1)
        {
            if (answer == 'y' || answer == 'Y')
                return 1;
            if (answer == 'n' || answer == 'N')
                return 0;
        }
    }
}

int main(int argc, char *argv[])
{    
    if (argc == 2 && strcmp(argv[1], "--benchmark") == 0)
    return benchmark();
    
    if (argc == 3 && strcmp(argv[1], "--file") == 0)
        return show_result(argv[2]) == 0;

    int heap = argc > 1 && strcmp(argv[1], "--heap") == 0;
    int index = 1 + heap;
    int interactive = argc == index;

    if (argc > index + 1 || (argc > index && argv[index][0] == '-'))
    {
        fprintf(stderr, "%s [--heap] [input.txt]\n%s --file result.txt\n", argv[0], argv[0]);
        return 1;
    }

    while (1)
    {
        deque d = {0};
        FILE *input = stdin;

        if (interactive == 1)
            puts("Введите целые числа через пробел:");
        else
        {
            char *name = argv[index];
            for (char *p = name; *p != '\0'; p++)
                if (*p == '/' || *p == '\\')
                    name = p + 1;

            char *result = "result.txt";
            while (*name != '\0' && tolower((unsigned char)*name) == *result)
            {
                name++;
                result++;
            }
            if (*name == '\0' && *result == '\0')
            {
                fputs("Для входных данных выберите другое имя файла.\n", stderr);
                return 1;
            }

            input = fopen(argv[index], "r");
            if (input == NULL)
            {
                perror(argv[index]);
                return 1;
            }
        }

        int ok = read_numbers(input, &d);
        if (interactive == 0)
            fclose(input);

        if (ok != 1)
        {
            while (d.size > 0)
                free(pop_front(&d));

            if (ok == -1)
            {
                fputs("Недостаточно памяти.\n", stderr);
                return 1;
            }

            fputs("Ошибка ввода. Ожидались целые числа.\n", stderr);
            if (interactive == 0 || feof(stdin) || ferror(stdin))
                return 1;
            continue;
        }

        FILE *output = fopen("result.txt", "w");
        ok = output != NULL;
        if (ok == 1)
            ok = write_row(output, "Исходная последовательность:", &d);

        if (ok == 1)
        {
            clock_t start = clock();
            if (heap == 1)
                heap_sort(&d, d.size);
            else
                bubble_sort(&d, d.size);
            clock_t end = clock();

            if (start != (clock_t)-1 && end >= start)
                printf("Время сортировки: %.6f с\n", (double)(end - start) / CLOCKS_PER_SEC);

            ok = write_row(output, "Отсортированная последовательность:", &d);
        }

        if (output != NULL && fclose(output) != 0)
            ok = 0;

        while (d.size > 0)
            free(pop_front(&d));

        if (ok == 0)
        {
            fputs("Ошибка записи result.txt\n", stderr);
            return 1;
        }

        if (show_result("result.txt") == 0)
            return 1;

        if (interactive == 0 || ask_repeat() == 0)
            return 0;
    }
}
