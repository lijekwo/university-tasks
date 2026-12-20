#ifndef FILE_H
#define FILE_H

#include "deque.h"
#include <stdio.h>

int read_numbers(FILE *file, deque *d);
int write_row(FILE *file, char *label, deque *d);
int show_result(char *filename);

#endif
