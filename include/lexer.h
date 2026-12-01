#ifndef LEXER_H
#define LEXER_H

#include "file_loader.h"
#include <stddef.h>
#include <stdint.h>

#include <stddef.h>
#include <stdlib.h>

typedef unsigned char Token;
enum {
    TOKEN_IDENTIFIER,
    TOKEN_COMMA,
    TOKEN_ASSIGNMENT,
    TOKEN_OPEN_BRACKET,
    TOKEN_CLOSE_BRACKET,
    TOKEN_OPEN_CURLY_BRACKET,
    TOKEN_CLOSE_CURLY_BRACKET,
    TOKEN_NUMERIC_LITERAL,
    TOKEN_ENDLINE,
    TOKEN_EOF,
    TOKEN_UNKNOWN
};

typedef unsigned char TypeMode;
enum {
    TAB_SPACE,
    ENDLINE,
    ALPHANUMERIC,
    SYMBOL,
    NUMERIC_LITERAL,
    UNKNOWN_MODE
};

typedef struct TokenPointer {
    size_t start;
    size_t len;
    Token token;
} TokenPointer;

TokenPointer lexer_scan(const FileString file_string, size_t index_position);

#endif
