#include "deque.h"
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
                int temp = 0;
                temp = current->data;
                current->data = next_node->data;
                next_node->data = temp;
            }
            current = current->next;
        }
    }
}

node *get_node(deque *d, int index)
{
    if (d == NULL || index < 0 || index >= d->size)
    {
        return NULL;
    }
    node *current = d->front;
    for (int i = 0; i < index; i++)
    {
        current = current->next;
    }
    return current;
}

void sift_down(deque *d, int root, int heap_size)
{
    int left = 2 * root + 1;
    int right = 2 * root + 2;
    int largest = root;

    node *root_node = get_node(d, root);
    node *largest_node = get_node(d, largest);

    if (left < heap_size && get_node(d, left)->data > largest_node->data)
    {
        largest = left;
    }

    if (right < heap_size && get_node(d, right)->data > get_node(d, largest)->data)
    {
        largest = right;
    }

    if (largest == root)
    {
        return;
    }

    largest_node = get_node(d, largest);

    int temp = root_node->data;
    root_node->data = largest_node->data;
    largest_node->data = temp;

    sift_down(d, largest, heap_size);
}

void heap_sort(deque* d){
    if (d == NULL || d->size < 2){
        return;
    }
    for (int i = d->size / 2; i > 0; i--){
        sift_down(d, i - 1, d->size);
    }
    for (int end = d->size - 1; end > 0; end--){
        node* first = d->front;
        node* last = get_node(d, end);
        int temp = first->data;
        first->data = last->data;
        last->data = temp;
        sift_down(d, 0, end);
    }
}