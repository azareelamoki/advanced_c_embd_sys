#include "dynamic_buffer.h"

int buffer_init(DynamicBuffer *buffer, size_t capacity) 
{
    if (capacity == 0 || capacity > (SIZE_MAX / sizeof(int))) {
        printf("Capacity out of range!\n");
        return -1;
    }

    if (buffer == NULL) {
        printf("Failed to initialize buffer!\n");
        return -1;
    }

    buffer->data = malloc(capacity * sizeof(int));
    
    if (buffer->data == NULL) {
        printf("Allocation failed when initializing buffer's data!");
        return -1;
    }
 
    buffer->capacity = capacity;
    buffer->size = 0;
     
    return 0;
} 
 
int buffer_push(DynamicBuffer *buffer, int value)
{
    if (buffer == NULL) {
        printf("Buffer is not initialized!\n");
        return -1;
    }

    if (buffer->capacity == 0) {
        printf("Capacity shoulde be different from 0!\n");
        return -1;
    }

    if(buffer->data == NULL) {
        printf("Error data might be corrupted!\n");
        return -1;
    }

    if (buffer->capacity < buffer->size) {
        printf("Action denied, size should always be lower than capacity!\n");
        return -1;
    }

    if (buffer->capacity > buffer->size) {
        buffer->data[buffer->size] = value;
    }

    else if (buffer->size == buffer->capacity && buffer->capacity > 0) {

        if (buffer->capacity > (SIZE_MAX / sizeof(int)) / 2) {
            printf("Capacity out of range!\n");
            return -1;
        }

        size_t new_capacity = buffer->capacity * 2;
        int *data_tmp = realloc(buffer->data, new_capacity * sizeof(int));
        if (data_tmp == NULL) {
            printf("Failed to extend capacity!\n");
            return -1;
        }

        buffer->data = data_tmp;
        buffer->capacity = new_capacity;
        buffer->data[buffer->size] = value;

    }

    buffer->size += 1;

    return 0;
}

void buffer_free(DynamicBuffer *buffer)
{
    if (buffer == NULL) {
        printf("Buffer is not initialized! Nothing to free!\n");
        return;
    }
    
    free(buffer->data);
    buffer->data = NULL;
    buffer->size = 0;
    buffer->capacity = 0;
    return;
}
