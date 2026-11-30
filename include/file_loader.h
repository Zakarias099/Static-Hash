#ifndef FILE_LOADER_H
#define FILE_LOADER_H

#include "status.h"
#include <stdlib.h>

typedef struct FileString {
    char *buffer;
    size_t length;
    Status status;
}FileString;

FileString load_file(const char *filename);
FileString move_filestring(FileString *src);
void free_filestring(FileString *filestring);


#endif
