#include "file.h"
#include "input.h"
#include "sort.h"

int write_row(FILE *file, char *label, deque *d)
{
    if (fputs(label, file) == EOF)
    {
        return 0;
    }

    for (int i = 0; i < deque_size(d); ++i)
    {
        int value;
        if (!deque_get(d, i, &value) || fprintf(file, " %d", value) < 0)
            return 0;
    }

    return fputc('\n', file) != EOF;
}

int save_result(deque *d, char *filename)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        return 0;
    }

    int saved = write_row(file, "Исходная последовательность:", d);
    if (saved)
    {
        bubble_sort(d);
        saved = write_row(file, "Отсортированная последовательность:", d);
    }

    if (fclose(file) == EOF)
    {
        return 0;
    }
    return saved;
}

static int print_line(FILE *file)
{
    int ch;
    int has_content = 0;

    while ((ch = fgetc(file)) != EOF)
    {
        if (ch == '\n')
            return has_content && putchar('\n') != EOF;
        has_content = 1;
        if (putchar(ch) == EOF)
            return 0;
    }

    if (ferror(file) || !has_content)
        return 0;
    return putchar('\n') != EOF;
}

int show_result(char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        perror(filename);
        return 0;
    }

    int ok = print_line(file) && print_line(file);
    if (fclose(file) == EOF)
        ok = 0;

    if (!ok)
        fprintf(stderr, "Не удалось прочитать результат из файла %s.\n", filename);
    return ok;
}
