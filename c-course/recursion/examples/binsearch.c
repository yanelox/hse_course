/* Бинарный поиск: рекурсивная и итеративная версии.
 * Контракт обеих: первый индекс, где a[i] >= key, либо n (если таких нет).
 */
#include <stdio.h>

static size_t binsearch(const int *a, size_t l, size_t r, int key)
{
    if (l == r)
        return l;
    size_t m = l + (r - l) / 2;
    if (a[m] < key)
        return binsearch(a, m + 1, r, key);
    return binsearch(a, l, m, key);
}

static size_t lower_bound(const int *a, size_t n, int key)
{
    size_t l = 0, r = n;
    while (l < r) {
        size_t m = l + (r - l) / 2;
        if (a[m] < key)
            l = m + 1;
        else
            r = m;
    }
    return l;
}

int main(void)
{
    const int a[] = { 1, 3, 3, 5, 7, 9, 9, 9, 13 };
    const size_t n = sizeof(a) / sizeof(a[0]);
    const int keys[] = { 0, 1, 2, 3, 4, 5, 9, 10, 13, 14 };

    for (size_t k = 0; k < sizeof(keys) / sizeof(keys[0]); ++k) {
        size_t r = binsearch(a, 0, n, keys[k]);
        size_t i = lower_bound(a, n, keys[k]);
        printf("lower_bound(%2d) = %zu (rec)  %zu (iter)  %s\n",
               keys[k], r, i, r == i ? "ok" : "РАСХОЖДЕНИЕ");
    }
    return 0;
}