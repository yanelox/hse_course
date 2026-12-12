/* Хвостовая рекурсия и оптимизация хвостового вызова (TCO).
 *
 * sum_to: весь накопленный результат передаётся вниз аргументом acc,
 * рекурсивный вызов — последняя операция: после его возврата функция
 * ничего не делает. Теоретически кадр можно снять ДО вызова (TCO),
 * и рекурсия превращается в цикл.
 *
 * Стандарт C99 этого НЕ гарантирует:
 *   gcc -O2 примеры/tail.c   -> компилятор превращает вызов в цикл
 *   gcc -O0 примеры/tail.c   -> честная рекурсия
 *
 * Прогон: ./tail 1000000  (по умолчанию миллион)
 *   -O2: мгновенный ответ 500000500000
 *   -O0: переполнение стека (программа аварийно завершается)
 */
#include <stdio.h>
#include <stdlib.h>

static unsigned long long sum_to(unsigned n, unsigned long long acc)
{
    if (n == 0)
        return acc;
    return sum_to(n - 1, acc + n);
}

int main(int argc, char **argv)
{
    unsigned long long n = 1000000;
    if (argc >= 2) {
        char *end = NULL;
        n = strtoull(argv[1], &end, 10);
        if (end == argv[1])
            n = 1000000;
    }
    printf("sum_to(%llu, 0) = %llu\n", n, sum_to(n, 0));
    return 0;
}