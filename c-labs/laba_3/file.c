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

int show_result(char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        perror(filename);
        return 0;
    }

    char original[2048];
    char sorted[2048];
    int read_both = read_line(file, original, sizeof original) == 1 &&
                    read_line(file, sorted, sizeof sorted) == 1;
    fclose(file);

    if (!read_both || original[0] == '\0' || sorted[0] == '\0')
    {
        fprintf(stderr, "Не удалось прочитать два ряда из файла %s.\n", filename);
        return 0;
    }

    puts(original);
    puts(sorted);
    return 1;
}