#include "file_loader.h"
#include "keyword_data.h"
#include "parser.h"
#include "status.h"
#include <stdio.h>

int main(void) {
    FileString filestring = {NULL, 0, NO_ERROR};
    KeywordData_Status parser_result = {{NULL, NULL, NULL, 0, 0, 0}, NO_ERROR};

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

    print_keyword_data_details(parser_result.data);

    return 0;
}
