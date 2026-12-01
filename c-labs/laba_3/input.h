#ifndef INPUT_H
#define INPUT_H
#include <stdio.h>
#include "deque.h"

int read_line(FILE *stream, char *line, size_t capacity);
int parse_numbers(char *line, deque *d);

#endif