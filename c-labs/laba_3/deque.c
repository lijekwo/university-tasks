#include "deque.h"
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
    struct node *prev;
};

void init_deque(deque* d){
    d->front = NULL;
    d->rear = NULL;
    d->size = 0;
    d->cursor = NULL;
    d->cursor_index = 0;
}

int push_back(deque* d, int value){
    node* new_node = malloc(sizeof *new_node);
    if (new_node == NULL){
        return 0;
    }
    new_node->data = value;
    new_node->next = NULL;
    new_node->prev = NULL;
    if (d->front == NULL){
        d->front = new_node;
        d->rear = new_node;
    } else {
        d->rear->next = new_node;
        new_node->prev = d->rear;
        d->rear = new_node;
    }
    d->size++;
    d->cursor = NULL;
    return 1;
}

int push_front(deque* d, int value){
    node* new_node = malloc(sizeof *new_node);
    if (new_node == NULL){
        return 0;
    }
    new_node->data = value;
    new_node->next = NULL;
    new_node->prev = NULL;
    if (d->front == NULL){
        d->front = new_node;
        d->rear = new_node;
    } else {
        d->front->prev = new_node;
        new_node->next = d->front;
        d->front = new_node;
    }
    d->size++;
    d->cursor = NULL;
    return 1;
}

void pop_front(deque* d){
    if (d->size == 0){
        return;
    }
    node* temp = d->front;
    d->front = d->front->next;
    if (d->front == NULL){
        d->rear = NULL;
    } else {
        d->front->prev = NULL;
    }
    d->size--;
    d->cursor = NULL;
    free(temp);
}

void pop_back(deque* d){
    if (d->size == 0){
        return;
    }
    node* temp = d->rear;
    d->rear = d->rear->prev;
    if (d->rear == NULL){
        d->front = NULL;
    } else {
        d->rear->next = NULL;
    }
    d->size--;
    d->cursor = NULL;
    free(temp);
}

void clear_deque(deque *d)
{
    while (d->front != NULL)
    {
        pop_front(d);
    }
}

int peek_front(const deque *d, int *value)
{
    if (d->front == NULL || value == NULL)
        return 0;
    *value = d->front->data;
    return 1;
}

int deque_size(const deque *d)
{
    return d->size;
}

static node *node_at(deque *d, int index)
{
    if (index < 0 || index >= d->size)
        return NULL;
    int from_front = index;
    int from_rear = d->size - 1 - index;
    int from_cursor = d->cursor ? abs(index - d->cursor_index) : d->size;
    node *current;
    if (from_cursor <= from_front && from_cursor <= from_rear)
    {
        current = d->cursor;
        for (int i = d->cursor_index; i < index; ++i)
            current = current->next;
        for (int i = d->cursor_index; i > index; --i)
            current = current->prev;
    }
    else if (from_front <= from_rear)
    {
        current = d->front;
        for (int i = 0; i < index; ++i)
            current = current->next;
    }
    else
    {
        current = d->rear;
        for (int i = d->size - 1; i > index; --i)
            current = current->prev;
    }
    d->cursor = current;
    d->cursor_index = index;
    return current;
}

int deque_get(deque *d, int index, int *value)
{
    if (value == NULL)
        return 0;
    node *current = node_at(d, index);
    if (current == NULL)
        return 0;
    *value = current->data;
    return 1;
}

int deque_set(deque *d, int index, int value)
{
    node *current = node_at(d, index);
    if (current == NULL)
        return 0;
    current->data = value;
    return 1;
}

int deque_swap(deque *d, int first, int second)
{
    node *a = node_at(d, first);
    node *b = node_at(d, second);
    if (a == NULL || b == NULL)
        return 0;
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
    return 1;
}
