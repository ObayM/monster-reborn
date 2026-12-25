#include "../decomp.h"

/* selects an entry from a per-side table, dispatches on its 12-bit field, then refreshes the two sides */
GAME_FN(0x56a680, CDECLCALL, uint32_t, sub_56a680, (uint32_t param_1, uint32_t param_2)) {
    uint32_t *entry = (uint32_t *)(0xa55d74 + param_2 * 0x24 * 4 + (param_1 & 1) * 0x351 * 4);
    uint32_t field = *(uint16_t *)entry & 0xfff;

    if (CALL(sub_567ad0, field) == 0) {
        uint32_t side = (*entry >> 12) & 1;
        CALL(sub_56cef0, side, entry);
    } else {
        uint32_t side = (*entry >> 12) & 1;
        CALL(CopyWordAndIncHigh_568d10, side, entry);
    }

    CALL(Board_RemoveMatching, param_1, param_2);
    return CALL(ClearSlot_56a5c0, param_1, param_2);
}
