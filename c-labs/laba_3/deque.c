#include "deque.h"

void push_front(deque *d, node *p)
{
    p->prev = 0;
    p->next = d->front;

    if (d->front == 0)
        d->rear = p;
    else
        d->front->prev = p;

    d->front = p;
    d->size++;
}

node *pop_front(deque *d)
{
    node *p = d->front;

    if (p == 0)
        return 0;

    d->front = p->next;

    if (d->front == 0)
        d->rear = 0;
    else
        d->front->prev = 0;

    p->next = 0;
    d->size--;

    return p;
}

void push_back(deque *d, node *p)
{
    p->next = 0;
    p->prev = d->rear;

    if (d->rear == 0)
        d->front = p;
    else
        d->rear->next = p;

    d->rear = p;
    d->size++;
}

node *pop_back(deque *d)
{
    node *p = d->rear;

    if (p == 0)
        return 0;

    d->rear = p->prev;

    if (d->rear == 0)
        d->front = 0;
    else
        d->rear->next = 0;

    p->prev = 0;
    d->size--;

    return p;
}