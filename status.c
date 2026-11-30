#include "status.h"
#include <stdio.h>

void print_status(Status status) {
    const char *error_strings[9] = {
        "NO_ERROR",
        "ALLOCATION_ERROR",
        "FILE_NOT_FOUND_ERROR",
        "OUT_OF_BOUND_ERROR",
        "ITEM_NOT_FOUND_ERROR",
        "SIZE_TOO_BIG_ERROR",
        "LENGTH_TOO_LONG_ERROR",
        "MISMATCH_EXPECTATION_ERROR",
        "READ_ERROR"
    };

    if (status > 9) {
        printf("UNKNOWN_ERROR");
        return;
    }

    printf("%s \n", error_strings[status]);
    return;
}
