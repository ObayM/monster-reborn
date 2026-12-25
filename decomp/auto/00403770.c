#include "../decomp.h"

/* allocates a 0xbc-byte object and populates it from reaction04/05.txt depending on a flag and param_1 */
GAME_FN(0x403770, CDECLCALL, uint32_t, BustUp_OnCardChanged, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t expected = (uint32_t)(uint8_t)(~Duel_Seats) & 1u;
    uint32_t mem;
    uint32_t result;

    (void)param_2;

    if (param_1 == expected) {
        mem = CALL(Mem_Alloc, 0xbc);
        if (mem != 0) {
            uint32_t value = (param_3 != 0) ? 0x1000004f : 0x10000050;
            result = CALL(BustUpReaction_Construct, mem, (uint32_t)STR(0x5eb578, "bust_up/reaction05.txt"), value, 1);
            return CALL(DuelField_AddOverlay, result);
        }
        return CALL(DuelField_AddOverlay, 0);
    }

    mem = CALL(Mem_Alloc, 0xbc);
    if (mem != 0) {
        result = CALL(BustUpReaction_Construct, mem, (uint32_t)STR(0x5eb590, "bust_up/reaction04.txt"), 0x10000058, 1);
        return CALL(DuelField_AddOverlay, result);
    }
    return CALL(DuelField_AddOverlay, 0);
}
