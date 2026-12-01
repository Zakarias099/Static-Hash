#include "parser.h"
#include "file_loader.h"
#include "keyword_data.h"
#include "parsing_error.h"
#include "status.h"
#include "lexer.h"
#include "char_manip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char MappingMode;
enum {
    KEY_ENUMERATION,
    KEY_VALUE_PAIR
};

KeywordData_Status start_parsing(FileString filestring, const char *filename) {

    KeywordData_Status result = {{NULL, NULL, NULL, 0, 0, 0}, NO_ERROR};
    TokenPointer lexer_result = {0,0,TOKEN_UNKNOWN};

    /* data for header parsing*/
    MappingMode mapping_mode = KEY_VALUE_PAIR;
    size_t current_index = 0;
    size_t line_count = 0;

    /* data for body parsing*/
    Value_Converter value_convert_result = {NO_ERROR, 0};
    KeywordData_Status new_data = {{NULL,NULL,NULL,0,0,0}, NO_ERROR};
    unsigned char keyword_count = 0;
    unsigned char longest_keyword = 0;
    unsigned char shortest_keyword = 255;
    size_t body_start_index, body_start_line = 0;
    size_t i, j = 0;


    /* header parsing */
    /* looking for open curly bracket */
    lexer_result = lexer_scan(filestring, current_index);

    if (lexer_result.token != TOKEN_OPEN_CURLY_BRACKET) {
        mismatch_parsing_open_curly_bracket(filestring, filename, current_index, line_count);
        result.status = MISMATCH_EXPECTATION_ERROR;
        free_filestring(&filestring);
        return result;
    }

    current_index += lexer_result.len;


    /* looking for enum or key header identifier */
    lexer_result = lexer_scan(filestring, current_index);

    if (lexer_result.token != TOKEN_IDENTIFIER) {
        mismatch_parsing_identifier(filestring, filename, current_index, line_count);
        result.status = MISMATCH_EXPECTATION_ERROR;
        free_filestring(&filestring);
        return result;
    }

    /* check whether its header mapping mode was key value pair or enum */
    if (lexer_result.len == 3 && memcmp(filestring.buffer + lexer_result.start, "key", 3) == 0) {
        mapping_mode = KEY_VALUE_PAIR;
    } else if (lexer_result.len == 4 && memcmp(filestring.buffer + lexer_result.start, "enum", 4) == 0) {
        mapping_mode = KEY_ENUMERATION;
    } else {
        result.status = MISMATCH_EXPECTATION_ERROR;
        mismatch_parsing_header_key_or_enum(filestring, filename, current_index, line_count);
        free_filestring(&filestring);
        return result;
    }

    current_index += lexer_result.len;

    /* looking for close curly bracket */
    lexer_result = lexer_scan(filestring, current_index);

    if (lexer_result.token != TOKEN_CLOSE_CURLY_BRACKET) {
        mismatch_parsing_close_curly_bracket(filestring, filename, current_index, line_count);
        result.status = MISMATCH_EXPECTATION_ERROR;
        free_filestring(&filestring);
        return result;
    }

    current_index += lexer_result.len;


    /* added looking for header if the mapping mode was key value pair */
    if (mapping_mode == KEY_VALUE_PAIR) {
        /* looking for comma */
        lexer_result = lexer_scan(filestring, current_index);

        if (lexer_result.token != TOKEN_COMMA) {
            mismatch_parsing_comma(filestring, filename, current_index, line_count);
            result.status = MISMATCH_EXPECTATION_ERROR;
            free_filestring(&filestring);
            return result;
        }

        current_index += lexer_result.len;

        /* looking for open curly bracket */
        lexer_result = lexer_scan(filestring, current_index);

        if (lexer_result.token != TOKEN_OPEN_CURLY_BRACKET) {
            mismatch_parsing_open_curly_bracket(filestring, filename, current_index, line_count);
            result.status = MISMATCH_EXPECTATION_ERROR;
            free_filestring(&filestring);
            return result;
        }

        current_index += lexer_result.len;


        /* looking for value header identifier */
        lexer_result = lexer_scan(filestring, current_index);

        if (lexer_result.token != TOKEN_IDENTIFIER) {
            mismatch_parsing_identifier(filestring, filename, current_index, line_count);
            result.status = MISMATCH_EXPECTATION_ERROR;
            free_filestring(&filestring);
            return result;
        }

        /* check whether its value header identifier was present or not when the mode is key value pair */
        if (lexer_result.len != 5 && memcmp(filestring.buffer + lexer_result.start, "value", 5) != 0) {
            result.status = MISMATCH_EXPECTATION_ERROR;
            mismatch_parsing_header_value(filestring, filename, current_index, line_count);
            free_filestring(&filestring);
            return result;
        }

        current_index += lexer_result.len;



        /* looking for close curly bracket */
        lexer_result = lexer_scan(filestring, current_index);

        if (lexer_result.token != TOKEN_CLOSE_CURLY_BRACKET) {
            mismatch_parsing_close_curly_bracket(filestring, filename, current_index, line_count);
            result.status = MISMATCH_EXPECTATION_ERROR;
            free_filestring(&filestring);
            return result;
        }

        current_index += lexer_result.len;
    }


    /* looking for endline */
    lexer_result = lexer_scan(filestring, current_index);

    if (lexer_result.token != TOKEN_ENDLINE) {
        mismatch_parsing_endline(filestring, filename, current_index, line_count);
        result.status = MISMATCH_EXPECTATION_ERROR;
        free_filestring(&filestring);
        return result;
    }

    current_index += lexer_result.len;
    line_count++;
    body_start_index = current_index;
    body_start_line = line_count;

    /* body parsing */
    if (mapping_mode == KEY_VALUE_PAIR) {
        while (TRUE) {
            /* looking for keywords */
            lexer_result = lexer_scan(filestring, current_index);

            if (keyword_count > 0 && lexer_result.token == TOKEN_EOF) {
                break;
            }

            if (lexer_result.token != TOKEN_IDENTIFIER) {
                mismatch_parsing_identifier(filestring, filename, current_index, line_count);
                result.status = MISMATCH_EXPECTATION_ERROR;
                free_filestring(&filestring);
                return result;
            }

            /* max keyword count = 255 */
            if (keyword_count >= 255) {
                parsing_keyword_count_exceeded(filestring, filename, current_index, line_count);
                free_filestring(&filestring);
                result.status = MAX_LIMIT_COUNT_EXCEEDED_ERROR;
                return result;
            }

            /* max keyword length = 255 */
            if (lexer_result.len > 255) {
                parsing_keyword_too_long(filestring, filename, current_index, line_count);
                free_filestring(&filestring);
                result.status = STRING_TOO_LONG_ERROR;
                return result;
            }

            /* update longest and shortest keyword */
            if (lexer_result.len > longest_keyword) {
                longest_keyword = (unsigned char) lexer_result.len;
            }

            if (lexer_result.len < shortest_keyword) {
                shortest_keyword = (unsigned char) lexer_result.len;
            }

            current_index += lexer_result.len;

            /* looking for comma */
            lexer_result = lexer_scan(filestring, current_index);

            if (lexer_result.token != TOKEN_COMMA) {
                mismatch_parsing_comma(filestring, filename, current_index, line_count);
                result.status = MISMATCH_EXPECTATION_ERROR;
                free_filestring(&filestring);
                return result;
            }

            current_index += lexer_result.len;

            /* looking for value pair with keyword */
            lexer_result = lexer_scan(filestring, current_index);

            if (lexer_result.token != TOKEN_NUMERIC_LITERAL) {
                mismatch_parsing_numeric_value(filestring, filename, current_index, line_count);
                result.status = MISMATCH_EXPECTATION_ERROR;
                free_filestring(&filestring);
                return result;
            }

            current_index += lexer_result.len;

            /* looking for endline */
            lexer_result = lexer_scan(filestring, current_index);

            if (lexer_result.token != TOKEN_ENDLINE && lexer_result.token != TOKEN_EOF) {
                mismatch_parsing_endline(filestring, filename, current_index, line_count);
                result.status = MISMATCH_EXPECTATION_ERROR;
                free_filestring(&filestring);
                return result;
            }

            current_index += lexer_result.len;

            line_count += 1;
            keyword_count++;
        }

        current_index = body_start_index;
        line_count = body_start_line;

        /* allocate memory for keyword data */
        new_data = allocate_keyword_data(shortest_keyword, longest_keyword, keyword_count);
        if (new_data.status != NO_ERROR) {
            result.status = new_data.status;
            free_filestring(&filestring);
            return result;
        }

        for (i = 0; i < keyword_count; i++) {
            lexer_result = lexer_scan(filestring, current_index);

            /* filling the keyword length */
            new_data.data.keywords_len[i] = (unsigned char) lexer_result.len;

            /* filling the keywords */
            for (j = 0; j < lexer_result.len; j++) {
                new_data.data.keywords[i * longest_keyword + j] = filestring.buffer[lexer_result.start + j];
            }

            current_index += lexer_result.len;

            lexer_result = lexer_scan(filestring, current_index);
            current_index += lexer_result.len;

            lexer_result = lexer_scan(filestring, current_index);

            /* filling the value */
            value_convert_result = value_converter(filestring, lexer_result.start, lexer_result.len);
            if (value_convert_result.status == MAX_DIGIT_EXCEEDED_ERROR) {
                result.status = MAX_DIGIT_EXCEEDED_ERROR;
                parsing_value_too_big(filestring, filename, current_index, line_count);
                free_filestring(&filestring);
                free_keyword_data(&new_data.data);
                return result;
            }

            new_data.data.values[i] = value_convert_result.value;

            current_index += lexer_result.len;
            lexer_result = lexer_scan(filestring, current_index);

            current_index += lexer_result.len;
            line_count++;
        }

        free_filestring(&filestring);
        result.data = new_data.data;
    }

    else if (mapping_mode == KEY_ENUMERATION) {

    }

    return result;
}
