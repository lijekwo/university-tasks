#ifndef DEQUE_H
#define DEQUE_H

typedef struct node{
    int data;
    struct node* next;
    struct node* prev;
} node;

typedef struct deque{
    node* front;
    node* rear;
    int size;
} deque;

void init_deque(deque* d);
void push_back(deque* d, int value);
void push_front(deque* d, int value);
void pop_front(deque* d);
void pop_back(deque* d);
void print_deque(deque* d);
void clear_deque(deque* d);

#endif DEQUE_H