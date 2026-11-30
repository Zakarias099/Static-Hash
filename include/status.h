#ifndef STATUS_H
#define STATUS_H

typedef unsigned char Status;
enum {
    NO_ERROR,
    ALLOCATION_ERROR,
    FILE_NOT_FOUND_ERROR,
    OUT_OF_BOUND_ERROR,
    ITEM_NOT_FOUND_ERROR,
    SIZE_TOO_BIG_ERROR,
    LENGTH_TOO_LONG_ERROR,
    MISMATCH_EXPECTATION_ERROR,
    READ_ERROR
};

void print_status(Status status);

#endif
