#include "../decomp.h"

GAME_FN(0x56a570, CDECLCALL, uint32_t, Place_MoveToGrave, (uint32_t param_1, int32_t param_2)) {
    uint32_t slot = ADDR(Place_Card) + (uint32_t)param_2 * 0x90u + (param_1 & 1u) * 0xd44u;
    CALL(Grave_AddCard, slot);
    CALL(Place_DropLinks, param_1, param_2);
    return CALL(Place_Clear, param_1, param_2);
}
