#include "../decomp.h"

/* scans a string for a char then inserts a global char at that spot and shifts the tail right by one */
GAME_FN(0x5c73fd, CDECLCALL, void, Crt_InsertDecimalPoint, (uint8_t *p)) {
    if (CALL(Crt_ToLower, (int32_t)(int8_t)*p) != 0x65) {
        uint32_t flag;
        do {
            p++;
            if (Locale_MaxCharBytes > 1) {
                flag = CALL(Char_GetTypeMask, (int32_t)(int8_t)*p, 4u);
            } else {
                uint8_t *tbl = GAME_VAR(uint8_t *, ADDR(Ctype_Table));
                flag = tbl[(int32_t)(int8_t)*p * 2] & 4u;
            }
        } while (flag != 0);
    }
    {
        uint8_t prev = *p;
        *p = Locale_DecimalPoint;
        p++;
        do {
            uint8_t c = *p;
            *p = prev;
            prev = c;
            p++;
        } while (p[-1] != 0);
    }
}
