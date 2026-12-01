#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "deque.h"
#include "sort.h"
#include "file.h"
#include "benchmark.h"

int main(int argc, char *argv[])
{
    int file_mode = 0;
    char *filename = NULL;

    if (argc == 2 && strcmp(argv[1], "--benchmark") == 0)
    {
        run_benchmarks();
        return 0;
    }
    else if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        file_mode = 1;
        filename = argv[2];
    }
    else if (argc != 1)
    {
        printf("Использование: program [--file имя_файла] или --benchmark\n");
        return 1;
    }

    char repeat = 'y';

    do
    {
        deque d;
        init_deque(&d);

        char input[1024];
        int valid_input = 0;

        while (!valid_input)
        {
            printf("Введите целые числа через пробел:\n");

            if (fgets(input, sizeof(input), stdin) == NULL)
            {
                printf("Ошибка чтения ввода.\n");
                clear_deque(&d);
                return 1;
            }

            if (strchr(input, '\n') == NULL && !feof(stdin))
            {
                int ch;

                while ((ch = getchar()) != '\n' && ch != EOF)
                {
                }

                printf("Слишком длинная строка. Попробуйте ещё раз.\n");
                continue;
            }

            char *current = input;
            int count = 0;
            int error = 0;

            while (*current != '\0')
            {
                while (*current == ' ' || *current == '\t' ||
                       *current == '\n' || *current == '\r')
                {
                    current++;
                }

                if (*current == '\0')
                {
                    break;
                }

                char *end;
                long number = strtol(current, &end, 10);

                if (end == current || number < INT_MIN || number > INT_MAX)
                {
                    error = 1;
                    break;
                }

                if (*end != ' ' && *end != '\t' &&
                    *end != '\n' && *end != '\r' && *end != '\0')
                {
                    error = 1;
                    break;
                }

                push_back(&d, (int)number);
                count++;

                current = end;
            }

            if (error || count == 0)
            {
                clear_deque(&d);
                init_deque(&d);
                printf("Ошибка! Введите только целые числа через пробел.\n");
            }
            else
            {
                valid_input = 1;
            }
        }

        printf("Исходная последовательность: ");
        print_deque(&d);
        printf("\n");

        if (file_mode)
        {
            if (!write_deque_to_file(&d, filename,
                                     "Исходная последовательность", "w"))
            {
                printf("Ошибка записи в файл.\n");
                clear_deque(&d);
                return 1;
            }
        }

        bubble_sort(&d);

        printf("Отсортированная последовательность: ");
        print_deque(&d);
        printf("\n");

        if (file_mode)
        {
            if (!write_deque_to_file(&d, filename,
                                     "Отсортированная последовательность", "a"))
            {
                printf("Ошибка записи в файл.\n");
                clear_deque(&d);
                return 1;
            }

            printf("Результаты сохранены в файл %s\n", filename);
        }

        clear_deque(&d);

        if (!file_mode)
        {
            printf("Повторить ввод? (y/n): ");

            if (scanf(" %c", &repeat) != 1)
            {
                repeat = 'n';
            }

            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
        }

    } while (!file_mode && (repeat == 'y' || repeat == 'Y'));

    return 0;
}
