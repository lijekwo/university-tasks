#include "benchmark.h"
#include "input.h"
#include "sort.h"
#include <stdio.h>
#include <time.h>

int load_case(char *filename, deque *d)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        perror(filename);
        return 0;
    }

    char line[1024];
    int read;

    while ((read = read_line(file, line, sizeof line)) == 1)
    {
        if (parse_numbers(line, d) != 1)
        {
            read = -1;
            break;
        }
    }

    int ok = read == 0 && !ferror(file);
    if (fclose(file) == EOF || !ok)
    {
        fprintf(stderr, "Ошибка при загрузке %s.\n", filename);
        return 0;
    }

    return 1;
}

int measure(char *filename, int size, double *bubble_ms, double *heap_ms)
{
    deque bubble;
    deque heap;
    init_deque(&bubble);
    init_deque(&heap);

    int ok = load_case(filename, &bubble) && deque_size(&bubble) == size;
    for (int i = 0; ok && i < size; ++i)
    {
        int value;
        ok = deque_get(&bubble, i, &value) && push_back(&heap, value);
    }

    if (ok)
    {
        clock_t start = clock();
        bubble_sort(&bubble);
        clock_t middle = clock();
        heap_sort(&heap);
        clock_t end = clock();

        ok = start != (clock_t)-1 && middle >= start && end >= middle;
        if (ok)
        {
            *bubble_ms += (double)(middle - start) * 1000 / CLOCKS_PER_SEC;
            *heap_ms += (double)(end - middle) * 1000 / CLOCKS_PER_SEC;
        }
    }

    ok = ok && deque_size(&bubble) == deque_size(&heap);
    int previous = 0;
    for (int i = 0; ok && i < deque_size(&bubble); ++i)
    {
        int a = 0, b = 0;
        ok = deque_get(&bubble, i, &a) && deque_get(&heap, i, &b) &&
             a == b && (i == 0 || previous <= a);
        previous = a;
    }
    clear_deque(&bubble);
    clear_deque(&heap);
    return ok;
}

int run_benchmarks(void)
{
    int sizes[] = {1000, 2000, 4000, 6000, 8000, 10000, 12000, 15000};
    int repeats = 7;
    int count = sizeof sizes / sizeof sizes[0];

    puts("elements,bubble_ms,heap_ms");

    for (int i = 0; i < count; i++)
    {
        char filename[64];
        snprintf(filename, sizeof filename, "tests/benchmark_%d.txt", sizes[i]);

        double bubble_ms = 0;
        double heap_ms = 0;

        for (int run = 0; run < repeats; run++)
        {
            if (!measure(filename, sizes[i], &bubble_ms, &heap_ms))
            {
                fprintf(stderr, "Не удалось завершить замер для %s.\n", filename);
                return 0;
            }
        }

        printf("%d,%.6f,%.6f\n", sizes[i], bubble_ms / repeats, heap_ms / repeats);
    }

    return 1;
}