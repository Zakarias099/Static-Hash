
#include "char_manip.h"
#include "status.h"

unsigned char is_num(const char x) {
    if (x >= 48 && x <= 57) {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_lowercase(const char x) {
    if (x >= 97 && x <= 122) {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_uppercase(const char x) {
    if (x >= 65 && x <= 90) {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_alphabet(const char x) {
    if (is_uppercase(x) || is_lowercase(x)) {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_alphanumeric(const char x) {
    if (is_alphabet(x) || is_num(x)) {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_tab_space(const char x) {
    if (x == ' ' || x == 9 || (x > '\n' && x <= '\r')) {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_endline(const char x) {
    if (x == '\n') {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_whitespace(const char x) {
    if (is_tab_space(x)||is_endline(x)) {
        return TRUE;
    }
    return FALSE;
}

TextLine find_next_endline(const FileString filestring, const size_t current_index) {
    TextLine result = {0,0};

    size_t index = 0;

    for (index = current_index; index < filestring.length; index++) {
        if (filestring.buffer[index] == '\n') {
            break;
        }
    }

    result.end = index;

    for (index = current_index; index > 0; index--) {
        if (filestring.buffer[index] == '\n') {
            break;
        }
    }

    if (index == 0) {
        result.start = 0;
        return result;
    }

    result.start = index+1;
    return result;
}

Value_Converter value_converter(
    const FileString filestring,
    const size_t start,
    const size_t length
) {
    Value_Converter result = {NO_ERROR, 0};
    size_t i = 0;
    unsigned short total = 0;
    unsigned short power = 1;

    if (length >= 5) {
        result.status = MAX_DIGIT_EXCEEDED_ERROR;
        return result;
    }

    for (i = length; i > 0; i--) {
        total += ((unsigned short) (filestring.buffer[start+i-1] - '0')) * power;
        power *= 10;
    }

    if (total > 9999) {
        result.status = MAX_DIGIT_EXCEEDED_ERROR;
        return result;
    }

    result.value = total;

    return result;
}
