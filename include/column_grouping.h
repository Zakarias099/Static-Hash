#ifndef COLUMN_GROUPING_H
#define COLUMN_GROUPING_H

#include "grouping_buffer.h"
#include "keyword_data.h"
#include "status.h"

typedef struct ColumnGrouping_KeywordLength_Result {
    KeywordData data;
    GroupingBuffer grouping_buffer;
    unsigned char all_separated;
    Status status;
}ColumnGrouping_KeywordLength_Result;

ColumnGrouping_KeywordLength_Result column_grouping_by_len(KeywordData keyword_data);

#endif
