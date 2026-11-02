#include <stddef.h>
#include <stdio.h>

int my_memcmp(const void *s1, const void *s2, size_t n)
{
    const unsigned char *p1 = s1;
    const unsigned char *p2 = s2;

    if (n == 0) return 0;

    while (n > 0) {
        if (*p1 != *p2 ) {
            return *p1 - *p2;
        }
        p1++;
        p2++;
        n--;
    }
    return 0;
}
