#include <stdio.h>
#include <string.h>
#include "benchmark.h"
#include "file.h"
#include "input.h"

int ask_repeat(void)
{
    char line[32];
    char answer;
    char extra;

    while (1)
    {
        puts("Повторить ввод? (y/n):");
        int read = read_line(stdin, line, sizeof line);
        if (read == 0)
        {
            return 0;
        }

        if (read == 1 && sscanf(line, " %c %c", &answer, &extra) == 1)
        {
            if (answer == 'y' || answer == 'Y')
            {
                return 1;
            }
            if (answer == 'n' || answer == 'N')
            {
                return 0;
            }
        }

        fputs("Введите y или n.\n", stderr);
    }
}

int main(int argc, char *argv[])
{
    char result[] = "result.txt";

    if (argc == 2 && strcmp(argv[1], "--benchmark") == 0)
    {
        return run_benchmarks() ? 0 : 1;
    }
    if (argc == 3 && strcmp(argv[1], "--file") == 0 && argv[2][0] != '\0')
    {
        return show_result(argv[2]) ? 0 : 1;
    }
    if (argc != 1)
    {
        fprintf(stderr, "Использование: %s [--file имя_файла | --benchmark]\n",
                argv[0]);
        return 1;
    }

    char line[1024];

    do
    {
        deque d;
        init_deque(&d);

        while (1)
        {
            puts("Введите целые числа через пробел:");
            int read = read_line(stdin, line, sizeof line);
            if (read == 0)
            {
                break;
            }

            int parsed = read == 1 ? parse_numbers(line, &d) : 0;
            if (parsed == 1)
            {
                break;
            }

            clear_deque(&d);
            if (parsed == -1)
            {
                fputs("Не удалось выделить память.\n", stderr);
                return 1;
            }
            fputs("Ошибка ввода. Введите целые числа через пробел.\n", stderr);
        }

        if (deque_size(&d) == 0)
        {
            break;
        }

        int saved = save_result(&d, result);
        clear_deque(&d);

        if (!saved)
        {
            fprintf(stderr, "Не удалось сохранить результат в %s.\n", result);
            return 1;
        }
        if (!show_result(result))
        {
            return 1;
        }
    } while (ask_repeat());

    if (ferror(stdin))
    {
        fputs("Ошибка чтения.\n", stderr);
        return 1;
    }

    return 0;
}