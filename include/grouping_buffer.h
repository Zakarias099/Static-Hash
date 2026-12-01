#ifndef GROUPING_BUFFER_H
#define GROUPING_BUFFER_H

#include "status.h"

typedef struct GroupingBuffer {
    unsigned char *start;
    unsigned char *count;
    unsigned char size;
}GroupingBuffer;

typedef struct GroupingBuffer_Status {
    GroupingBuffer grouping_buffer;
    Status status;
}GroupingBuffer_Status;

GroupingBuffer_Status allocate_grouping_buffer(const unsigned char size);
void free_grouping_buffer(GroupingBuffer *grouping_buffer);

#endif
