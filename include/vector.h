#ifndef UNSIGNED_CHAR_VECTOR_H
#define UNSIGNED_CHAR_VECTOR_H

#include "status.h"
#include <stdlib.h>

typedef struct UnsignedChar_Vector {
    unsigned char *buffer;
    size_t size;
    size_t capacity;
}UnsignedChar_Vector;

typedef struct UnsignedChar_Vector_Status {
    UnsignedChar_Vector data;
    Status status;
}UnsignedChar_Vector_Status;

UnsignedChar_Vector_Status allocate_unsigned_char_vector(size_t capacity);
Status reallocate_unsigned_char_vector(UnsignedChar_Vector *vector, size_t capacity);
Status insert_unsigned_char_vector(UnsignedChar_Vector *vector, unsigned char data);
UnsignedChar_Vector move_unsigned_char_vector(UnsignedChar_Vector *vector);
void free_unsigned_char_vector(UnsignedChar_Vector *vector);



#endif
