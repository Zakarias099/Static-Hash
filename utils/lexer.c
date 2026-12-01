#include "lexer.h"
#include "char_manip.h"


TypeMode type_check(const char x) {
    if (is_alphanumeric(x) == TRUE) {
        return ALPHANUMERIC;
    }

    else if (is_tab_space(x) == TRUE) {
        return TAB_SPACE;
    }

    else if (is_endline(x) == TRUE) {
        return ENDLINE;
    }

    else {
        return SYMBOL;
    }
}

Token token_symbol_enum_check(const char x) {
    switch (x) {
        case '=':
            return TOKEN_ASSIGNMENT;

        case '(':
            return TOKEN_OPEN_BRACKET;

        case ')':
            return TOKEN_CLOSE_BRACKET;

        case '{':
            return TOKEN_OPEN_CURLY_BRACKET;

        case '}':
            return TOKEN_CLOSE_CURLY_BRACKET;

        case ',':
            return TOKEN_COMMA;

        default:
            return TOKEN_UNKNOWN;
    }
}

TokenPointer lexer_scan(const FileString file_string, const size_t index_position) {
    TokenPointer tokenpointer = {0,0,TOKEN_UNKNOWN};

    TypeMode prev_mode = TAB_SPACE;
    TypeMode current_mode = TAB_SPACE;

    size_t head = index_position;
    size_t tail = index_position;

    while (head < file_string.length) {
        current_mode = type_check(file_string.buffer[head]);

        if (prev_mode == NUMERIC_LITERAL && is_num(file_string.buffer[head]) == TRUE) {
            current_mode = NUMERIC_LITERAL;
        }

        if (current_mode != prev_mode || (current_mode == SYMBOL && prev_mode == SYMBOL)) {

            if (current_mode == ALPHANUMERIC && is_num(file_string.buffer[head]) == TRUE) {
                current_mode = NUMERIC_LITERAL;
            }

            switch (prev_mode) {
                case TAB_SPACE:
                    tail = head;
                    prev_mode = current_mode;
                    head++;
                    continue;

                case ALPHANUMERIC:
                    tokenpointer.token = TOKEN_IDENTIFIER;
                    tokenpointer.start = tail;
                    tokenpointer.len = head - tail;

                    tail = head;
                    prev_mode = current_mode;
                    head++;

                    return tokenpointer;

                case SYMBOL:
                    tokenpointer.token = token_symbol_enum_check(file_string.buffer[tail]);
                    tokenpointer.start = tail;
                    tokenpointer.len = head - tail;

                    tail = head;
                    prev_mode = current_mode;
                    head++;

                    return tokenpointer;

                case NUMERIC_LITERAL:
                    tokenpointer.token = TOKEN_NUMERIC_LITERAL;
                    tokenpointer.start = tail;
                    tokenpointer.len = head - tail;

                    tail = head;
                    prev_mode = current_mode;
                    head++;

                    return tokenpointer;

                case ENDLINE:
                    tokenpointer.token = TOKEN_ENDLINE;
                    tokenpointer.start = tail;
                    tokenpointer.len = head - tail;

                    tail = head;
                    prev_mode = current_mode;
                    head++;

                    return tokenpointer;

                default:
                    break;
            }
        }
        head++;
    }

    if (head >= file_string.length) {
        tokenpointer.token = TOKEN_EOF;
        tokenpointer.start = file_string.length;
        tokenpointer.len = 0;
    };


    return tokenpointer;


}
