/* print_binary: печать числа в двоичной системе без перевода строки.
 * Эталонные тесты из презентации семинара.
 */
#include <stdio.h>

void print_binary(unsigned n)
{
    if (n < 2) {
        putchar('0' + (int)n);
        return;
    }
    print_binary(n / 2);
    putchar('0' + (int)(n % 2));
}

int main(void)
{
    const unsigned cases[] = { 0, 1, 3, 15, 16, 25, 1024, 4294967295u };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        printf("%10u -> ", cases[i]);
        print_binary(cases[i]);
        putchar('\n');
    }
    return 0;
}