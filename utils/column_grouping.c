#include "column_grouping.h"
#include "char_manip.h"
#include "grouping_buffer.h"
#include "keyword_data.h"
#include "status.h"
#include <stdlib.h>
#include <string.h>

typedef struct Pair_Check_Result {
    unsigned char no_pair_left;
    unsigned char pair_index_location;
}Pair_Check_Result;


Pair_Check_Result no_pair_left_check(const GroupingBuffer grouping) {
    Pair_Check_Result result = {0,0};
    unsigned char i = 0;
    for (i = 0; i < grouping.size; i++) {
        if (grouping.count[i] > 1) {
            result.no_pair_left = FALSE;
            result.pair_index_location = i;
            return result;
        }
    }
    result.no_pair_left = TRUE;
    return result;
}

void generating_grouping_buffer_base_on_keywords_length(const KeywordData keyword_data, GroupingBuffer grouping) {
    unsigned char i = 0;
    unsigned char prev = 0;
    unsigned char offset = 0;


    for (i = 0; i < keyword_data.keyword_count; i++) {
        grouping.count[keyword_data.keywords_len[i]]++;
    }

    for (i = 0; i < keyword_data.longest_len + 1; i++) {
        prev = grouping.count[i];
        grouping.start[i] = offset;
        offset += prev;
    }
}

ColumnGrouping_KeywordLength_Result column_grouping_by_len(KeywordData keyword_data) {
    ColumnGrouping_KeywordLength_Result result = {
        {NULL,NULL,NULL,0,0,0},
        {NULL,0,0},
        FALSE,
        NO_ERROR
    };

    GroupingBuffer_Status new_grouping_buffer = {{NULL, 0, 0}, NO_ERROR};

    Pair_Check_Result pair_check_result = {FALSE, 0};

    char *keywords_copy = NULL;
    unsigned char *keywords_len_copy = NULL;
    unsigned short *values_copy = NULL;
    unsigned char *grouping_start_copy = NULL;

    unsigned char current_keyword_length = 0;
    unsigned char target_index = 0;
    unsigned char i = 0;

    new_grouping_buffer = allocate_grouping_buffer(keyword_data.longest_len + 1);
    if (new_grouping_buffer.status != NO_ERROR) {
        free_keyword_data(&keyword_data);
        result.status = new_grouping_buffer.status;
        return result;
    }

    keywords_copy = (char *) calloc(keyword_data.keyword_count * keyword_data.longest_len, sizeof(char));
    if (keywords_copy == NULL) {
        free_keyword_data(&keyword_data);
        free_grouping_buffer(&new_grouping_buffer.grouping_buffer);
        result.status = ALLOCATION_ERROR;
        return result;
    }

    keywords_len_copy = (unsigned char *) calloc(keyword_data.keyword_count, sizeof(unsigned char));
    if (keywords_len_copy == NULL) {
        free_keyword_data(&keyword_data);
        free_grouping_buffer(&new_grouping_buffer.grouping_buffer);
        free(keywords_copy);
        result.status = ALLOCATION_ERROR;
        return result;
    }

    values_copy = (unsigned short *) calloc(keyword_data.keyword_count, sizeof(unsigned short));
    if (values_copy == NULL) {
        free_keyword_data(&keyword_data);
        free_grouping_buffer(&new_grouping_buffer.grouping_buffer);
        free(keywords_copy);
        free(keywords_len_copy);
        result.status = ALLOCATION_ERROR;
        return result;
    }

    grouping_start_copy = (unsigned char *) malloc(keyword_data.keyword_count * sizeof(unsigned char));
    if (grouping_start_copy == NULL) {
        free_keyword_data(&keyword_data);
        free_grouping_buffer(&new_grouping_buffer.grouping_buffer);
        free(keywords_copy);
        free(keywords_len_copy);
        free(values_copy);
        result.status = ALLOCATION_ERROR;
        return result;
    }

    generating_grouping_buffer_base_on_keywords_length(keyword_data, new_grouping_buffer.grouping_buffer);
    memcpy(grouping_start_copy, new_grouping_buffer.grouping_buffer.start, keyword_data.longest_len + 1);

    for (i = 0; i < keyword_data.keyword_count; i++) {
        current_keyword_length = keyword_data.keywords_len[i];
        target_index = grouping_start_copy[current_keyword_length];

        memcpy(
            keywords_copy + target_index * keyword_data.longest_len,
            keyword_data.keywords + i * keyword_data.longest_len,
            keyword_data.keywords_len[i]
        );

        keywords_len_copy[target_index] = keyword_data.keywords_len[i];
        values_copy[target_index] = keyword_data.values[i];

        grouping_start_copy[current_keyword_length]++;
    }

    free(grouping_start_copy);
    free(keyword_data.keywords);
    free(keyword_data.keywords_len);
    free(keyword_data.values);

    keyword_data.keywords = keywords_copy;
    keyword_data.keywords_len = keywords_len_copy;
    keyword_data.values = values_copy;

    pair_check_result = no_pair_left_check(new_grouping_buffer.grouping_buffer);
    if (pair_check_result.no_pair_left == TRUE) {
        result.all_separated = TRUE;
    }

    result.data = keyword_data;
    result.grouping_buffer = new_grouping_buffer.grouping_buffer;
    return result;
}
