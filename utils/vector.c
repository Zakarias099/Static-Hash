#include "vector.h"
#include "status.h"
#include <stdlib.h>


UnsignedChar_Vector_Status allocate_unsigned_char_vector(size_t capacity) {
    UnsignedChar_Vector_Status result = {{NULL,0,0}, NO_ERROR};
    UnsignedChar_Vector new_data = {NULL,0,0};

    new_data.capacity = capacity;
    new_data.size = 0;
    new_data.buffer = (unsigned char *) malloc(sizeof(unsigned char) * capacity);
    if (new_data.buffer == NULL) {
        result.status = ALLOCATION_ERROR;
        return result;
    }

    result.data = new_data;
    return result;
}

Status reallocate_unsigned_char_vector(UnsignedChar_Vector *vector, size_t capacity){
    unsigned char *new_buffer = NULL;

    new_buffer = realloc(vector->buffer, capacity);
    if (new_buffer == NULL) {
        return ALLOCATION_ERROR;
    }

    vector->buffer = new_buffer;
    vector->capacity = capacity;

    return NO_ERROR;
}

Status insert_unsigned_char_vector(UnsignedChar_Vector *vector, unsigned char data) {
    Status status = NO_ERROR;
    if (vector->size + 1 >= vector->capacity) {
        status = reallocate_unsigned_char_vector(vector, vector->capacity*2);
        if (status != NO_ERROR) {
            return status;
        }
    }

    vector->buffer[vector->size] = data;
    vector->size++;

    return status;
}

UnsignedChar_Vector move_unsigned_char_vector(UnsignedChar_Vector *src) {
    UnsignedChar_Vector result = {NULL, 0, 0};

    result.buffer = src->buffer;
    result.size = src->size;
    result.capacity = src->capacity;

    src->buffer = NULL;
    src->size = 0;
    src->capacity = 0;

    return result;
}

void free_unsigned_char_vector(UnsignedChar_Vector *vector) {
    free(vector->buffer);

    vector->buffer = NULL;
    vector->size = 0;
    vector->capacity = 0;
}
