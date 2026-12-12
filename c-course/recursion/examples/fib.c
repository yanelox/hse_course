/* Числа Фибоначчи: наивная рекурсия против итерации.
 *
 * Использование:
 *   ./fib rec 40   — только рекурсивная версия
 *   ./fib iter 40  — только итеративная версия
 *   ./fib 40       — обе версии и сравнение результатов
 */
#include <stdio.h>
#include <stdlib.h>

static unsigned long long fib_rec(unsigned n)
{
    if (n < 2)
        return n;
    return fib_rec(n - 1) + fib_rec(n - 2);
}

static unsigned long long fib_iter(unsigned n)
{
    unsigned long long a = 0, b = 1;
    for (unsigned i = 0; i < n; ++i) {
        unsigned long long next = a + b;
        a = b;
        b = next;
    }
    return a;
}

int main(int argc, char **argv)
{
    unsigned n = 35;
    int mode = -1; /* 0 = rec, 1 = iter, -1 = обе */

    if (argc >= 2) {
        char *end = NULL;
        n = (unsigned)strtoul(argv[argc - 1], &end, 10);
        if (end == argv[argc - 1])
            n = 35;
    }
    if (argc >= 3 && argv[1][0] == 'r')
        mode = 0;
    else if (argc >= 3 && argv[1][0] == 'i')
        mode = 1;

    if (mode != 1) {
        printf("fib_rec(%u)  = %llu\n", n, fib_rec(n));
    }
    if (mode != 0) {
        printf("fib_iter(%u) = %llu\n", n, fib_iter(n));
    }
    if (mode == -1 && fib_rec(n) != fib_iter(n))
        printf("ВНИМАНИЕ: версии разошлись!\n");
    return 0;
}