#include "sort.h"

/* All element access goes through deque functions; no extra arrays. */
void bubble_sort(deque *d)
{
    int size = deque_size(d);
    for (int i = 0; i < size - 1; ++i)
    {
        int changed = 0;
        for (int j = 0; j < size - 1 - i; ++j)
        {
            int left, right;
            deque_get(d, j, &left);
            deque_get(d, j + 1, &right);
            if (left > right)
            {
                deque_swap(d, j, j + 1);
                changed = 1;
            }
        }
        if (!changed)
            break;
    }
}

static void sift_down(deque *d, int root, int size)
{
    while (root < size / 2)
    {
        int child = root * 2 + 1;
        int root_value, child_value;
        deque_get(d, root, &root_value);
        deque_get(d, child, &child_value);
        if (child + 1 < size)
        {
            int right_value;
            deque_get(d, child + 1, &right_value);
            if (right_value > child_value)
            {
                ++child;
                child_value = right_value;
            }
        }
        if (root_value >= child_value)
            break;
        deque_swap(d, root, child);
        root = child;
    }
}

void heap_sort(deque *d)
{
    int size = deque_size(d);
    for (int i = size / 2; i > 0; --i)
        sift_down(d, i - 1, size);
    for (int end = size - 1; end > 0; --end)
    {
        deque_swap(d, 0, end);
        sift_down(d, 0, end);
    }
}
