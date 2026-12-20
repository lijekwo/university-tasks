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
} deque;

void push_front(deque *d, node *p);
void push_back(deque *d, node *p);
node *pop_front(deque *d);
node *pop_back(deque *d);

#endif
