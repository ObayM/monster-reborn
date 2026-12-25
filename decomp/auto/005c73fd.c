#include "../decomp.h"

/* scans a string for a char then inserts a global char at that spot and shifts the tail right by one */
GAME_FN(0x5c73fd, CDECLCALL, void, Crt_InsertDecimalPoint, (uint8_t *text)) {
    uint8_t *p = text;
    if (CALL(Crt_ToLower, (int32_t)(int8_t)*p) != 'e') {
        uint32_t flags;
        do {
            p++;
            if (Locale_MaxCharBytes > 1) flags = CALL(Char_GetTypeMask, (int32_t)(int8_t)*p, 4);
            else flags = GAME_VAR(uint8_t *, ADDR(Ctype_Table))[(int32_t)(int8_t)*p * 2] & 4;
        } while (flags != 0);
    }
    uint8_t prev = *p;
    *p++ = Locale_DecimalPoint;
    do {
        uint8_t c = *p;
        *p++ = prev;
        prev = c;
    } while (p[-1] != 0);
}
