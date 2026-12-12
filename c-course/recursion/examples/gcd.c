/* НОД по Евклиду: рекурсивная и итеративная версии. */
#include <stdio.h>

static unsigned gcd_rec(unsigned a, unsigned b)
{
    if (b == 0)
        return a;
    return gcd_rec(b, a % b);
}

static unsigned gcd_iter(unsigned a, unsigned b)
{
    while (b != 0) {
        unsigned r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int main(void)
{
    const unsigned xs[] = { 1071, 462, 5, 0, 100, 48, 17, 289, 0 };
    for (size_t i = 0; xs[i] != 0 || xs[i + 1] != 0; ++i)
        printf("gcd(%4u, %4u) = %u (rec)  %u (iter)\n",
               xs[i], xs[i + 1],
               gcd_rec(xs[i], xs[i + 1]),
               gcd_iter(xs[i], xs[i + 1]));
    return 0;
}