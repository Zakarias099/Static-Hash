#ifndef KEYWORD_DATA_H
#define KEYWORD_DATA_H

#include "status.h"

typedef struct KeywordData {
    char *keywords;
    unsigned char *keywords_len;
    unsigned short *values;
    unsigned char keyword_count;
    unsigned char shortest_len;
    unsigned char longest_len;
} KeywordData;

typedef struct KeywordData_Status {
    KeywordData data;
    Status status;
}KeywordData_Status;

KeywordData_Status allocate_keyword_data(
    const unsigned char shortest_len,
    const unsigned char longest_len,
    const unsigned char keyword_count
);

KeywordData move_keyword_data(KeywordData *src);
void free_keyword_data(KeywordData *src);

void print_keyword_data(const KeywordData data);
void print_keyword_data_details(const KeywordData data);

#endif
