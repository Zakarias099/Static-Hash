#include "file_loader.h"
#include "status.h"
#include <stdlib.h>
#include <stdio.h>

FileString load_file(const char *filename) {
    FileString result = {NULL, 0, NO_ERROR};

    FILE *file_pointer = NULL;
    char *buffer = NULL;
    long file_length = 0;
    size_t len = 0;

    file_pointer = fopen(filename, "rb");
    if (file_pointer == NULL) {
        result.status = FILE_NOT_FOUND_ERROR;
        return result;
    }

    fseek(file_pointer, 0, SEEK_END);
    file_length = ftell(file_pointer);
    fseek(file_pointer, 0, SEEK_SET);

    if (file_length < 0) {
        fclose(file_pointer);

        result.status = READ_ERROR;
        return result;
    }

    len = (size_t) file_length;

    buffer = (char*) malloc(sizeof(char) * (len+1));
    if (buffer == NULL) {
        fclose(file_pointer);

        result.status = ALLOCATION_ERROR;
        return result;
    }

    fread(buffer, 1, len, file_pointer);
    buffer[len] = '\0';

    result.status = NO_ERROR;
    result.buffer = buffer;
    result.length = len;

    fclose(file_pointer);

    return result;
}

FileString move_filestring(FileString *src) {
    FileString result = {NULL, 0, NO_ERROR};

    result.buffer = src->buffer;
    result.length = src->length;
    result.status = src->status;

    src->buffer = NULL;
    src->length = 0;
    src->status = NO_ERROR;

    return result;
}

void free_filestring(FileString *filestring) {
    free(filestring->buffer);

    filestring->buffer = NULL;
    filestring->length = 0;
    filestring->status = NO_ERROR;
}
