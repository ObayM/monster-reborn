#include "../decomp.h"

/* triggers bust-up reaction05 load when the 16-bit value leaves the window [last, last+8) */
GAME_FN(0x403700, CDECLCALL, void, BustUp_OnTurn, (uint32_t param_1)) {
    uint32_t v;
    uint32_t obj;
    if (param_1 != ((uint32_t)(uint8_t)~Duel_Seats & 1)) {
        return;
    }
    v = GAME_VAR(uint32_t, ADDR(Duel_Turn)) & 0xffff;
    if ((int32_t)v < BustUp_LastTurn || BustUp_LastTurn + 8 <= (int32_t)v) {
        GAME_VAR(uint32_t, ADDR(BustUp_LastTurn)) = v;
        obj = CALL(Mem_Alloc, 0xbc);
        if (obj != 0) {
            uint32_t r = CALL(BustUpReaction_Construct, obj, (uint32_t)STR(0x5eb578, "bust_up/reaction05.txt"), 0x10000041, 1);
            CALL(DuelField_AddOverlay, r);
            return;
        }
        CALL(DuelField_AddOverlay, 0);
    }
}
