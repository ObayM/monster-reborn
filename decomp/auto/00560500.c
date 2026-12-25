#include "../decomp.h"

GAME_FN(0x560500, CDECLCALL, uint32_t, Parse_QuotedInt, (uint8_t **cursor, int32_t *value)) {
    if (CALL(Parse_SkipSpace, cursor))
        return 0xffffffffu;
    if (**cursor != '"')
        return 3;

    (*cursor)++;
    *value = 0;

    int32_t sign = 1;
    uint8_t c = **cursor;
    if (c == '+') {
        (*cursor)++;
    } else if (c == '-') {
        sign = -1;
        (*cursor)++;
    }

    uint32_t read = 1;
    c = **cursor;
    while ((int8_t)c >= '0' && (int8_t)c <= '9') {
        read = 0;
        *value = *value * 10 + ((int8_t)c - '0');
        (*cursor)++;
        c = **cursor;
    }

    *value = *value * sign;

    if (**cursor != '"')
        return 3;
    (*cursor)++;
    return read;
}
