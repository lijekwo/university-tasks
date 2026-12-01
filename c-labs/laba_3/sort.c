#include "sort.h"

void bubble_sort(deque *d)
{
    if (d->size < 2)
    {
        return;
    }

    for (int i = 0; i < d->size - 1; i++)
    {
        node *current = d->front;

        for (int j = 0; j < d->size - 1 - i; j++)
        {
            node *next_node = current->next;

            if (current->data > next_node->data)
            {
                int temp = current->data;
                current->data = next_node->data;
                next_node->data = temp;
            }

            current = next_node;
        }
    }
}

node *left_child(node *parent, int index, node *last, int size)
{
    const int child = 2 * index + 1;
    const int from_parent = child - index;
    const int from_last = size - 1 - child;

    if (from_parent <= from_last)
    {
        for (int step = 0; step < from_parent; step++)
        {
            parent = parent->next;
        }
        return parent;
    }

    for (int step = 0; step < from_last; step++)
    {
        last = last->prev;
    }

    return last;
}

void sift_down(node *root, int index, node *last, int size)
{
    const int value = root->data;

    while (index < size / 2)
    {
        node *child = left_child(root, index, last, size);
        int child_index = 2 * index + 1;

        if (child_index + 1 < size && child->next->data > child->data)
        {
            child = child->next;
            child_index++;
        }
        if (value >= child->data)
        {
            break;
        }

        root->data = child->data;
        root = child;
        index = child_index;
    }

    root->data = value;
}

void heap_sort(deque *d)
{
    if (d->size < 2)
    {
        return;
    }

    int index = d->size / 2 - 1;
    node *parent = d->front;

    for (int step = 0; step < index; step++)
    {
        parent = parent->next;
    }

    for (int count = index + 1; count > 0; count--)
    {
        sift_down(parent, count - 1, d->rear, d->size);
        parent = parent->prev;
    }

    node *last = d->rear;
    for (int size = d->size; size > 1; size--)
    {
        int maximum = d->front->data;
        d->front->data = last->data;
        last->data = maximum;

        last = last->prev;
        sift_down(d->front, 0, last, size - 1);
    }
}