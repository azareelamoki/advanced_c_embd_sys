#include <stdio.h>
#include <string.h>

void *my_memchr(const void *s, int c, size_t n)
{
    const unsigned char *src = s;
    
    if(n == 0) return NULL;

    while (n > 0 && *src != (unsigned char)c) {
        src++;
        n--;
    }

    if (n != 0)
        return (void *)src;
    
    return NULL;
}
