#ifndef DEQUE_H
#define DEQUE_H

typedef struct node
{
    int data;
    struct node *next;
    struct node *prev;
} node;

typedef struct deque
{
    node *front;
    node *rear;
    int size;
    node *cursor;
    int cursor_index;
} deque;

void init_deque(deque *d);
int push_back(deque *d, int value);
int push_front(deque *d, int value);
void pop_front(deque *d);
void pop_back(deque *d);
void clear_deque(deque *d);

int deque_size(const deque *d);
int deque_get(deque *d, int index, int *value);
int deque_set(deque *d, int index, int value);
int deque_swap(deque *d, int first, int second);

#endif