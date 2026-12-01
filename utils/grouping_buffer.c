#include "grouping_buffer.h"
#include "status.h"
#include <stdlib.h>


GroupingBuffer_Status allocate_grouping_buffer(const unsigned char size) {
    GroupingBuffer_Status result = {{NULL, 0, 0}, NO_ERROR};
    GroupingBuffer new_data = {NULL, 0, 0};

    new_data.size = size;
    new_data.start = (unsigned char *) calloc(size, sizeof(unsigned char));
    if (new_data.start == NULL) {
        result.status = ALLOCATION_ERROR;
        return result;
    }

    new_data.count = (unsigned char *) calloc(size, sizeof(unsigned char));
    if (new_data.count == NULL) {
        free(new_data.start);
        result.status = ALLOCATION_ERROR;
        return result;
    }

    result.grouping_buffer = new_data;
    return result;
}

void free_grouping_buffer(GroupingBuffer *grouping_buffer) {
    free(grouping_buffer->start);
    free(grouping_buffer->count);

    grouping_buffer->start = NULL;
    grouping_buffer->count = NULL;
    grouping_buffer->size = 0;
}
