#include "file_loader.h"
#include "status.h"
#include <stdio.h>

int main(void) {
    const char *filename = "test_input/input.txt";
    FileString filestring = {NULL, 0, NO_ERROR};

    filestring = load_file(filename);
    if (filestring.status != NO_ERROR) {
        print_status(filestring.status);
        return 1;
    }

    printf("%s", filestring.buffer);
    return 0;
}
