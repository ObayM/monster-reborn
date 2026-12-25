#include "../decomp.h"

/* Checks a mode flag, allocates an object, and passes it to a registration function. */
GAME_FN(0x403b70, CDECLCALL, uint32_t, BustUp_PlayLine08, (uint32_t param_1)) {
    uint32_t expected = (~(uint32_t)Duel_Seats) & 1u;
    uint32_t obj;

    if (param_1 != expected) {
        return expected;
    }

    obj = CALL(Mem_Alloc, 0xbc);
    if (obj != 0) {
        uint32_t v = CALL(BustUpReaction_Construct, obj, STR(0x5eb5c0, "bust_up/reaction08.txt"), 0x10000030, 1);
        return CALL(DuelField_AddOverlay, v);
    }

    return CALL(DuelField_AddOverlay, 0);
}
