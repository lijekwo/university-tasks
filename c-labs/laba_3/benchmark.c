#include "benchmark.h"
#include "deque.h"
#include "sort.h"
#include <stdio.h>
#include <time.h>

void run_benchmarks(void)
{
    int sizes[] = {100, 1000, 2000, 4000, 6000, 8000, 10000, 15000};
    int count = sizeof(sizes) / sizeof(sizes[0]);

    printf("Сравнение скорости сортировок\n\n");

    printf("%12s | %22s | %22s\n",
           "Элементы", "Пузырьковая (мс)", "Пирамидальная (мс)");

    printf("-------------+------------------------+-----------------------\n");

    for (int i = 0; i < count; i++)
    {
        deque bubble;
        deque heap;

        init_deque(&bubble);
        init_deque(&heap);

        for (int j = 0; j < sizes[i]; j++)
        {
            int value = (j * 7919 + 1237) % 100003;

            push_back(&bubble, value);
            push_back(&heap, value);
        }

        clock_t start = clock();
        bubble_sort(&bubble);
        clock_t end = clock();

        double bubble_time =
            (double)(end - start) * 1000 / CLOCKS_PER_SEC;

        start = clock();
        heap_sort(&heap);
        end = clock();

        double heap_time =
            (double)(end - start) * 1000 / CLOCKS_PER_SEC;

        printf("%12d | %22.3f | %22.3f\n",
               sizes[i], bubble_time, heap_time);

        clear_deque(&bubble);
        clear_deque(&heap);
    }
}
