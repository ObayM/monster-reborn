#include "../decomp.h"

/* Checks a mode flag, allocates an object, and passes it to a registration function. */
GAME_FN(0x403b70, CDECLCALL, uint32_t, sub_403b70, (uint32_t param_1)) {
    uint32_t expected = (~(uint32_t)GAME_VAR(uint8_t, Duel_Seats)) & 1u;
    uint32_t obj;

    if (param_1 != expected) {
        return expected;
    }

    obj = CALL(new_54a1d0, 0xbc);
    if (obj != 0) {
        uint32_t v = CALL(sub_4166f0, obj, STR(0x5eb5c0, "bust_up/reaction08.txt"), 0x10000030, 1);
        return CALL(sub_44bad0, v);
    }

    return CALL(sub_44bad0, 0);
}
