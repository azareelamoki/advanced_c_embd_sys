#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>
#include <assert.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} DynamicBuffer;

int buffer_init(DynamicBuffer *buffer, size_t capacity);
int buffer_push(DynamicBuffer *buffer, int value);
void buffer_free(DynamicBuffer *buffer);