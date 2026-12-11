#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} DynamicBuffer;
