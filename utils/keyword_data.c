#include "keyword_data.h"
#include "status.h"
#include <stdlib.h>
#include <stdio.h>

KeywordData_Status allocate_keyword_data(
    const unsigned char shortest_len,
    const unsigned char longest_len,
    const unsigned char keyword_count
) {
    KeywordData_Status result = {{NULL,NULL,NULL,0,0,0}, NO_ERROR};
    KeywordData new_data = {NULL,NULL,NULL,0,0,0};

    new_data.keyword_count = keyword_count;
    new_data.longest_len = longest_len;
    new_data.shortest_len = shortest_len;

    new_data.keywords = (char *) calloc(keyword_count * longest_len, sizeof(char));
    if (new_data.keywords == NULL) {
        result.status = ALLOCATION_ERROR;
        return result;
    }

    new_data.keywords_len = (unsigned char *) calloc(keyword_count, sizeof(unsigned char));
    if (new_data.keywords_len == NULL) {
        free(new_data.keywords);
        result.status = ALLOCATION_ERROR;
        return result;
    }

    new_data.values = (unsigned short *) calloc(keyword_count, sizeof(unsigned short));
    if (new_data.values == NULL) {
        free(new_data.keywords);
        free(new_data.keywords_len);
        result.status = ALLOCATION_ERROR;
        return result;
    }

    result.data = new_data;
    return result;
}

KeywordData move_keyword_data(KeywordData *src) {
    KeywordData result = {NULL,NULL,NULL,0,0,0};

    result.keywords = src->keywords;
    result.keywords_len = src->keywords_len;
    result.values = src->values;
    result.keyword_count = src->keyword_count;
    result.longest_len = src->longest_len;
    result.shortest_len = src->shortest_len;

    src->keywords = NULL;
    src->keywords_len = NULL;
    src->values = NULL;
    src->keyword_count = 0;
    src->longest_len = 0;
    src->shortest_len = 0;

    return result;
}
void free_keyword_data(KeywordData *src) {
    free(src->keywords);
    free(src->keywords_len);
    free(src->values);

    src->keywords = NULL;
    src->keywords_len = NULL;
    src->values = NULL;
    src->keyword_count = 0;
    src->longest_len = 0;
    src->shortest_len = 0;
}

void print_keyword_data(const KeywordData data) {
    unsigned char i = 0;

    for (i = 0; i < data.keyword_count; i++) {
        printf("%.*s \n", data.keywords_len[i], data.keywords + i * data.longest_len);
    }
    printf("\n");
}

void print_keyword_data_details(const KeywordData data) {
    unsigned char i = 0;

    for (i = 0; i < data.keyword_count; i++) {
        printf("%.*s \n", data.keywords_len[i], data.keywords + i * data.longest_len);
    }
    printf("\n");

    for (i = 0; i < data.keyword_count; i++) {
        printf("%d \n", data.keywords_len[i]);
    }
    printf("\n");

    for (i = 0; i < data.keyword_count; i++) {
        printf("%d \n", data.values[i]);
    }
    printf("\n");

}
