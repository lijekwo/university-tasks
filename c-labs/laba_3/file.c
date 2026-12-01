#include "file.h"
#include <stdio.h>

int write_deque_to_file(deque *d, char *filename, char *label, char* mode)
{
    if (d == NULL)
    {
        return 0;
    }
    FILE *file = fopen(filename, mode);

    if (file == NULL)
    {
        return 0;
    }

    fprintf(file, "%s: ", label);
    node *current = d->front;

    while (current != NULL)
    {
        fprintf(file, "%d ", current->data);
        current = current->next;
    }
    fprintf(file, "\n");
    fclose(file);

    return 1;
}