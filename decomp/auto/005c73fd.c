#include "../decomp.h"

/* scans a string for a char then inserts a global char at that spot and shifts the tail right by one */
GAME_FN(0x5c73fd, CDECLCALL, void, sub_5c73fd, (uint8_t *p)) {
    if (CALL(CRT_ToLower_5c4193, (int32_t)(int8_t)*p) != 0x65) {
        uint32_t flag;
        do {
            p++;
            if (GAME_VAR(int32_t, 0x5f11f4) > 1) {
                flag = CALL(Char_GetTypeMask, (int32_t)(int8_t)*p, 4u);
            } else {
                uint8_t *tbl = GAME_VAR(uint8_t *, 0x5f0fe8);
                flag = tbl[(int32_t)(int8_t)*p * 2] & 4u;
            }
        } while (flag != 0);
    }
    {
        uint8_t prev = *p;
        *p = GAME_VAR(uint8_t, 0x5f11f8);
        p++;
        do {
            uint8_t c = *p;
            *p = prev;
            prev = c;
            p++;
        } while (p[-1] != 0);
    }
}
