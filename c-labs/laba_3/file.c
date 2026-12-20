#include "file.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>

int read_numbers(FILE *file, deque *d)
{
    int capacity = 2000000;
    char *line = malloc(capacity);
    if (line == NULL)
        return -1;

    int ok = 1;

    while (ok == 1 && fgets(line, capacity, file) != NULL)
    {
        if (strchr(line, '\n') == NULL && feof(file) == 0)
        {
            while (fgets(line, capacity, file) != NULL && strchr(line, '\n') == NULL)
                continue;
            ok = 0;
            break;
        }

        char *word = strtok(line, " \t\r\n");

        while (word != NULL)
        {
            char *end;
            long long value = strtoll(word, &end, 10);

            if (*end != '\0' || value < INT_MIN || value > INT_MAX || d->size == INT_MAX)
            {
                ok = 0;
                break;
            }

            node *p = malloc(sizeof(node));

            if (p == NULL)
            {
                ok = -1;
                break;
            }

            p->data = (int)value;
            push_back(d, p);

            word = strtok(NULL, " \t\r\n");
        }

        if (file == stdin)
            break;
    }

    free(line);

    if (ok != 1)
        return ok;

    return ferror(file) == 0 && d->size > 0;
}

int write_row(FILE *file, char *label, deque *d)
{
    int ok = fputs(label, file) >= 0;
    int n = d->size;

    for (int i = 0; i < n; i++)
    {
        node *p = pop_front(d);

        if (fprintf(file, " %d", p->data) < 0)
            ok = 0;

        push_back(d, p);
    }

    return ok && fputc('\n', file) != EOF;
}

int show_result(char *filename)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        perror(filename);
        return 0;
    }

    char line[1024];
    int ok = 1;

    while (fgets(line, sizeof line, file) != NULL)
    {
        if (fputs(line, stdout) == EOF)
        {
            ok = 0;
            break;
        }
    }

    if (ferror(file))
        ok = 0;

    if (fclose(file) != 0)
        ok = 0;

    return ok;
}