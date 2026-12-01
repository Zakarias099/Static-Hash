#include "parsing_error.h"
#include "char_manip.h"
#include <stdio.h>

void mismatch_parsing_open_curly_bracket(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error '{' expected \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}

void mismatch_parsing_close_curly_bracket(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error '}' expected \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}

void mismatch_parsing_identifier(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error identifier expected \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}

void mismatch_parsing_header_key_or_enum(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error expected identifier 'enum' or 'key' \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}

void mismatch_parsing_comma(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error ',' expected \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}

void mismatch_parsing_header_value(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error expected identifier 'value' \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}

void mismatch_parsing_endline(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error newline expected \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}

void mismatch_parsing_numeric_value(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error numeric value expected \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}

void parsing_keyword_count_exceeded(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error keyword limit exceeded (max keywords count : 255) \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}

void parsing_keyword_too_long(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error keyword length exceeded (max keywords length : 255) \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}

void parsing_value_too_big(
    const FileString filestring,
    const char *filename,
    const size_t current_index,
    const size_t line_count
) {
    TextLine text_line = find_next_endline(filestring, current_index);
    text_line = find_next_endline(filestring, current_index);
    fprintf(stderr, "%s:%ld:%ld Error keyword length exceeded (max keywords length : 255) \n", filename, line_count, current_index);
    fprintf(stderr, "|   %.*s\n", (int)(text_line.end), filestring.buffer + text_line.start);
    fprintf(stderr, "|   %*s^\n", (int)(current_index - text_line.start), "");
}
