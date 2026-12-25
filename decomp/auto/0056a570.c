#include "../decomp.h"

GAME_FN(0x56a570, CDECLCALL, uint32_t, sub_56a570, (uint32_t param_1, int32_t param_2)) {
    uint32_t slot = 0x00a55d74u + (uint32_t)param_2 * 0x90u + (param_1 & 1u) * 0xd44u;
    CALL(Card_AppendEntry, slot);
    CALL(Board_RemoveMatching, param_1, param_2);
    return CALL(ClearSlot_56a5c0, param_1, param_2);
}
