/* Факториал: рекурсивная и итеративная версии. */
#include <stdio.h>

static unsigned long long fact_rec(unsigned n)
{
    if (n <= 1)
        return 1;
    return n * fact_rec(n - 1);
}

static unsigned long long fact_iter(unsigned n)
{
    unsigned long long r = 1;
    for (unsigned i = 2; i <= n; ++i)
        r *= i;
    return r;
}

int main(void)
{
    for (unsigned n = 0; n <= 20; ++n)
        printf("fact(%2u) = %12llu (rec)  %12llu (iter)\n",
               n, fact_rec(n), fact_iter(n));
    return 0;
}