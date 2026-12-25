#include "../decomp.h"

/* triggers bust-up reaction05 load when the 16-bit value leaves the window [last, last+8) */
GAME_FN(0x403700, CDECLCALL, void, sub_403700, (uint32_t param_1)) {
    uint32_t v;
    uint32_t obj;
    if (param_1 != ((uint32_t)(uint8_t)~GAME_VAR(uint8_t, Duel_Seats) & 1)) {
        return;
    }
    v = GAME_VAR(uint32_t, Duel_Turn) & 0xffff;
    if ((int32_t)v < GAME_VAR(int32_t, 0x5eb558) || GAME_VAR(int32_t, 0x5eb558) + 8 <= (int32_t)v) {
        GAME_VAR(uint32_t, 0x5eb558) = v;
        obj = CALL(new_54a1d0, 0xbc);
        if (obj != 0) {
            uint32_t r = CALL(sub_4166f0, obj, (uint32_t)STR(0x5eb578, "bust_up/reaction05.txt"), 0x10000041, 1);
            CALL(sub_44bad0, r);
            return;
        }
        CALL(sub_44bad0, 0);
    }
}
