#include "column_grouping.h"
#include "file_loader.h"
#include "keyword_data.h"
#include "parser.h"
#include "status.h"
#include <stdio.h>
#include "char_manip.h"

int main(void) {
    FileString filestring = {NULL, 0, NO_ERROR};
    KeywordData_Status parser_result = {
        {NULL, NULL, NULL, 0, 0, 0},
        NO_ERROR
    };

    ColumnGrouping_KeywordLength_Result grouping_by_length_result = {
        {NULL,NULL,NULL,0,0,0},
        {NULL,0,0},
        FALSE,
        NO_ERROR
    };

    const char *filename = "test_input/input.txt";

    filestring = load_file(filename);
    if (filestring.status != NO_ERROR) {
        print_status(filestring.status);
        return 1;
    }

    parser_result = start_parsing(move_filestring(&filestring), filename);
    if (parser_result.status != NO_ERROR) {
        print_status(parser_result.status);
        return 1;
    }

    grouping_by_length_result = column_grouping_by_len(move_keyword_data(&parser_result.data));
    if (grouping_by_length_result.status != NO_ERROR) {
        print_status(grouping_by_length_result.status);
        return 1;
    }

    printf("%p\n", parser_result.data.keywords);
    print_keyword_data_details(grouping_by_length_result.data);


    return 0;
}
