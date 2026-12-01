#include "deque.h"
#include <stdlib.h>

void init_deque(deque* d){
    d->front = NULL;
    d->rear = NULL;
    d->size = 0;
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
    free(temp);
}

void clear_deque(deque *d)
{
    while (d->front != NULL)
    {
        pop_front(d);
    }
}
