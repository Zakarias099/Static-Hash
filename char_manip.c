
#include "char_manip.h"

unsigned char is_num(char x) {
    if (x >= 48 && x <= 57) {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_lowercase(char x) {
    if (x >= 97 && x <= 122) {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_uppercase(char x) {
    if (x >= 65 && x <= 90) {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_alphabet(char x) {
    if (is_uppercase(x) || is_lowercase(x)) {
        return TRUE;
    }
    return FALSE;
}

unsigned char is_alphanumeric(char x) {
    if (is_alphabet(x) || is_num(x)) {
        return TRUE;
    }
    return FALSE;
}
