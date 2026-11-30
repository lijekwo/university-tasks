#include "deque.h"
#include <stdlib.h>
#include <stdio.h>

void init_deque(deque* d){
    d->front = NULL;
    d->rear = NULL;
    d->size = 0;
}

void push_back(deque* d, int value){
    node* new_node = malloc(sizeof(node));
    if (new_node == NULL){
        return;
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
}

void push_front(deque* d, int value){
    node* new_node = malloc(sizeof(node));
    if (new_node == NULL){
        return;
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

void print_deque(deque* d){
    node* current = d->front;
    while (current != NULL){
        printf("%d ", current->data);
        current = current->next;
    }
}

void clear_deque(deque* d){
    node* current = d->front;
    node* next_node = NULL;
    while (current != NULL){
        next_node = current->next;
        free(current);
        current = next_node;
    }
    d->front = NULL;
    d->rear = NULL;
    d->size = 0;
}