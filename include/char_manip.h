#ifndef CHAR_MANIP_H
#define CHAR_MANIP_H

#include <stdlib.h>
#include "file_loader.h"

#define TRUE 1
#define FALSE 0

typedef struct TextLine {
    size_t start;
    size_t end;
}TextLine;

typedef struct Value_Converter {
    Status status;
    unsigned short value;
} Value_Converter;

unsigned char is_num(const char x);
unsigned char is_alphabet(const char x);
unsigned char is_lowercase(const char x);
unsigned char is_uppercase(const char x);
unsigned char is_alphanumeric(const char x);
unsigned char is_tab_space(const char x);
unsigned char is_endline(const char x);
unsigned char is_whitespace(const char x);

TextLine find_next_endline(
    const FileString filestring,
    const size_t current_index
);

Value_Converter value_converter(
    const FileString filestring,
    const size_t start,
    const size_t length
);

#endif
