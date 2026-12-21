#include "benchmark.h"
#include "deque.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int benchmark(void)
{
    int sizes[] = {100, 500, 1000, 2000, 5000,
                   10000, 20000, 30000, 40000, 50000,
                   60000, 70000, 80000, 90000, 100000};

    int count = sizeof(sizes) / sizeof(sizes[0]);

    printf("n run bubble(s) heap(s)\n");

    for (int i = 0; i < count; i++)
    {
        int n = sizes[i];

        char name[100];
        sprintf(name, "tests/benchmark_%d.txt", n);

        for (int j = 0; j < 3; j++)
        {
            FILE *input = fopen(name, "r");
            if (input == NULL)
            {
                fprintf(stderr, "Cannot open %s\n", name);
                return 1;
            }

            deque a = {0};
            deque b = {0};

            for (int k = 0; k < n; k++)
            {
                int value;
                if (fscanf(input, "%d", &value) != 1)
                    break;

                node *p = malloc(sizeof(node));
                node *q = malloc(sizeof(node));

                if (p == NULL || q == NULL)
                {
                    free(p);
                    free(q);

                    while (a.size > 0)
                        free(pop_front(&a));

                    while (b.size > 0)
                        free(pop_front(&b));

                    fclose(input);
                    return 1;
                }

                p->data = value;
                q->data = value;

                push_back(&a, p);
                push_back(&b, q);
            }

            int extra;
            int status = fscanf(input, "%d", &extra);
            int error = ferror(input);
            fclose(input);

            if (a.size != n || status != EOF || error)
            {
                fprintf(stderr, "Invalid data in %s\n", name);

                while (a.size > 0)
                    free(pop_front(&a));

                while (b.size > 0)
                    free(pop_front(&b));

                return 1;
            }

            clock_t start = clock();
            bubble_sort(&a, n);
            clock_t end = clock();

            double bubble = (double)(end - start) / CLOCKS_PER_SEC;

            start = clock();
            heap_sort(&b, n);
            end = clock();

            double heap = (double)(end - start) / CLOCKS_PER_SEC;

            printf("%d %d %.6f %.6f\n", n, j + 1, bubble, heap);
            fflush(stdout);

            while (a.size > 0)
                free(pop_front(&a));

            while (b.size > 0)
                free(pop_front(&b));
        }
    }

    return 0;
}