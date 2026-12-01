#ifndef PARSING_ERROR_H
#define PARSING_ERROR_H

#include "file_loader.h"
#include <stdlib.h>

void mismatch_parsing_open_curly_bracket(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

void mismatch_parsing_close_curly_bracket(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

void mismatch_parsing_identifier(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

void mismatch_parsing_header_key_or_enum(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

void mismatch_parsing_comma(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

void mismatch_parsing_header_value(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

void mismatch_parsing_endline(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

void mismatch_parsing_numeric_value(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

void parsing_keyword_count_exceeded(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

void parsing_keyword_too_long(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

void parsing_value_too_big(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
);

#endif
