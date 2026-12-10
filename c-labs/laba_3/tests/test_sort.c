#include "../deque.h"
#include "../sort.h"
#include <limits.h>
#include <stdio.h>

static int check_sorted(deque *d, int count)
{
    if (deque_size(d) != count)
        return 0;
    int previous = 0;
    for (int i = 0; i < count; ++i)
    {
        int value;
        if (!deque_get(d, i, &value))
            return 0;
        if (i != 0 && previous > value)
            return 0;
        previous = value;
    }
    return 1;
}

static int check_case(const int *values, int count)
{
    deque bubble, heap;
    init_deque(&bubble);
    init_deque(&heap);
    int ok = 1;
    for (int i = 0; ok && i < count; ++i)
        ok = push_back(&bubble, values[i]) && push_back(&heap, values[i]);

    if (ok)
    {
        bubble_sort(&bubble);
        heap_sort(&heap);
        ok = check_sorted(&bubble, count) && check_sorted(&heap, count);
    }
    for (int i = 0; ok && i < count; ++i)
    {
        int a, b;
        ok = deque_get(&bubble, i, &a) && deque_get(&heap, i, &b) && a == b;
    }
    clear_deque(&bubble);
    clear_deque(&heap);
    return ok;
}

int main(void)
{
    const int one[] = {42};
    const int same[] = {7, 7, 7, 7, 7};
    const int ascending[] = {-5, -1, 0, 3, 9, 100};
    const int descending[] = {100, 9, 3, 0, -1, -5};
    const int mixed[] = {INT_MAX, INT_MIN, 0, -1, 1, INT_MIN, INT_MAX};

    if (!check_case(NULL, 0) ||
        !check_case(one, 1) ||
        !check_case(same, 5) ||
        !check_case(ascending, 6) ||
        !check_case(descending, 6) ||
        !check_case(mixed, 7))
    {
        fputs("Basic sorting test FAILED.\n", stderr);
        return 1;
    }
    
    unsigned int seed = 123456789u;
    int random_values[251];
    for (int length = 0; length <= 251; ++length)
    {
        for (int i = 0; i < length; ++i)
        {
            seed = seed * 1664525u + 1013904223u;
            random_values[i] = (int)(seed % 2001u) - 1000;
        }
        if (!check_case(random_values, length))
        {
            fprintf(stderr, "Sorting test FAILED at length %d.\n", length);
            return 1;
        }
    }

    deque d;
    init_deque(&d);
    int value = 0;
    if (deque_get(&d, 0, &value) || deque_swap(&d, 0, 0) ||
        deque_set(&d, -1, 1))
    {
        fputs("Deque boundary test FAILED.\n", stderr);
        return 1;
    }
    if (!push_front(&d, 10) || !push_back(&d, 20) ||
        !deque_swap(&d, 0, 1) || !deque_get(&d, 0, &value) ||
        value != 20)
    {
        fputs("Deque operation test FAILED.\n", stderr);
        clear_deque(&d);
        return 1;
    }
    pop_front(&d);
    pop_back(&d);
    if (deque_size(&d) != 0)
    {
        fputs("Deque cleanup test FAILED.\n", stderr);
        clear_deque(&d);
        return 1;
    }
    clear_deque(&d);
    puts("All deque and sorting tests PASSED.");
    return 0;
}
