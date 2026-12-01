#include "status.h"
#include <stdio.h>

#define TOTAL_STATUS 12

void print_status(Status status) {
    const char *error_strings[TOTAL_STATUS] = {
        "NO_ERROR",
        "ALLOCATION_ERROR",
        "FILE_NOT_FOUND_ERROR",
        "OUT_OF_BOUND_ERROR",
        "ITEM_NOT_FOUND_ERROR",
        "SIZE_TOO_BIG_ERROR",
        "LENGTH_TOO_LONG_ERROR",
        "MISMATCH_EXPECTATION_ERROR",
        "READ_ERROR",
        "MAX_LIMIT_COUNT_EXCEEDED_ERROR",
        "STRING_TOO_LONG_ERROR",
        "MAX_DIGIT_EXCEEDED_ERROR"
    };

    if (status > TOTAL_STATUS) {
        printf("UNKNOWN_ERROR");
        return;
    }

    printf("%s \n", error_strings[status]);
    return;
}
