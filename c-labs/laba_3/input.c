#include "input.h"
#include <limits.h>
#include <stdlib.h>

int read_line(FILE *stream, char *line, size_t capacity)
{
    size_t length = 0;
    int valid = 1;
    int ch;

    while ((ch = fgetc(stream)) != EOF && ch != '\n')
    {
        if (ch == '\0' || length == capacity - 1)
        {
            valid = 0;
        }
        else
        {
            line[length++] = (char)ch;
        }
    }
    line[length] = '\0';

    if (ferror(stream) || (ch == EOF && length == 0 && valid))
    {
        return 0;
    }
    return valid ? 1 : -1;
}

int is_separator(char symbol)
{
    return symbol == ' ' || symbol == '\t';
}

int parse_numbers(char *line, deque *d)
{
    int initial_size = deque_size(d);

    while (*line != '\0')
    {
        if (is_separator(*line))
        {
            line++;
            continue;
        }

        char *end;
        long long value = strtoll(line, &end, 10);

        if (end == line || value < INT_MIN || value > INT_MAX ||
            (*end != '\0' && !is_separator(*end)))
        {
            return 0;
        }
        if (!push_back(d, (int)value))
        {
            return -1;
        }

        line = end;
    }

    return deque_size(d) > initial_size;
}