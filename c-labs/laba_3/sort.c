#include "sort.h"

void bubble_sort(deque *d)
{
    int size = deque_size(d);
    for (int i = 0; i < size - 1; ++i)
    {
        int current;
        int changed = 0;
        if (!peek_front(d, &current))
            return;
        pop_front(d);

        for (int j = 0; j < size - 1 - i; ++j)
        {
            int next;
            if (!peek_front(d, &next))
                return;
            pop_front(d);
            if (current > next)
            {
                if (!push_back(d, next))
                    return;
                changed = 1;
            }
            else
            {
                if (!push_back(d, current))
                    return;
                current = next;
            }
        }

        if (!push_back(d, current))
            return;

        for (int j = 0; j < i; ++j)
        {
            int value;
            if (!peek_front(d, &value))
                return;
            pop_front(d);
            if (!push_back(d, value))
                return;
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
        if (!deque_get(d, root, &root_value) ||
            !deque_get(d, child, &child_value))
            return;

        if (child + 1 < size)
        {
            int right_value;
            if (!deque_get(d, child + 1, &right_value))
                return;
            if (right_value > child_value)
            {
                ++child;
                child_value = right_value;
            }
        }
        if (root_value >= child_value)
            break;
        if (!deque_swap(d, root, child))
            return;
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
        if (!deque_swap(d, 0, end))
            return;
        sift_down(d, 0, end);
    }
}
