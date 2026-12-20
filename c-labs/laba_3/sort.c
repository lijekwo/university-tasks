#include "sort.h"
#include <stddef.h>

void bubble_sort(deque *d, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int changed = 0;
        node *a = pop_front(d);

        for (int j = 0; j < n - 1 - i; j++)
        {
            node *b = pop_front(d);

            if (a->data > b->data)
            {
                push_back(d, b);
                changed = 1;
            }
            else
            {
                push_back(d, a);
                a = b;
            }
        }

        push_back(d, a);

        for (int j = 0; j < i; j++)
            push_back(d, pop_front(d));

        if (changed == 0)
            break;
    }
}

void heap_sort(deque *d, int n)
{
    deque temp = {0};
    deque sorted = {0};
    int start = n / 2;
    int size = n;

    while (size > 1)
    {
        if (start > 0)
            start--;
        else
        {
            node *first = pop_front(d);
            node *last = pop_back(d);
            int maximum = first->data;
            first->data = last->data;
            last->data = maximum;
            push_front(&sorted, last);
            push_front(d, first);
            size--;
        }

        int root = start;
        while (root < size / 2)
        {
            int left = 2 * root + 1;
            int right = left + 1;

            for (int i = 0; i < root; i++)
                push_front(&temp, pop_front(d));

            node *parent = pop_front(d);

            for (int i = root + 1; i < left; i++)
                push_front(&temp, pop_front(d));

            node *a = pop_front(d);
            node *b = NULL;
            if (right < size)
                b = pop_front(d);

            node *child = a;
            int next = left;
            if (b != NULL && b->data > a->data)
            {
                child = b;
                next = right;
            }

            int changed = child->data > parent->data;
            if (changed == 1)
            {
                int value = parent->data;
                parent->data = child->data;
                child->data = value;
            }

            if (b != NULL)
                push_front(d, b);
            push_front(d, a);

            for (int i = root + 1; i < left; i++)
                push_front(d, pop_front(&temp));

            push_front(d, parent);

            for (int i = 0; i < root; i++)
                push_front(d, pop_front(&temp));

            if (changed == 0)
                break;

            root = next;
        }
    }

    for (int i = 1; i < n; i++)
        push_back(d, pop_front(&sorted));
}