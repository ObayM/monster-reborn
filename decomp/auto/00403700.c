#include "../decomp.h"

/* triggers bust-up reaction05 load when the 16-bit value leaves the window [last, last+8) */
GAME_FN(0x403700, CDECLCALL, void, sub_403700, (uint32_t param_1)) {
    uint32_t v;
    uint32_t obj;
    if (param_1 != ((uint32_t)(uint8_t)~GAME_VAR(uint8_t, 0xa54e5c) & 1)) {
        return;
    }
    v = GAME_VAR(uint32_t, 0xa577f8) & 0xffff;
    if ((int32_t)v < GAME_VAR(int32_t, 0x5eb558) || GAME_VAR(int32_t, 0x5eb558) + 8 <= (int32_t)v) {
        GAME_VAR(uint32_t, 0x5eb558) = v;
        obj = CALL_CDECL(0x54a1d0, 0xbc);
        if (obj != 0) {
            uint32_t r = CALL_THIS(0x4166f0, obj, (uint32_t)0x5eb578, 0x10000041, 1);
            CALL_CDECL(0x44bad0, r);
            return;
        }
        CALL_CDECL(0x44bad0, 0);
    }
}
