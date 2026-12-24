#include "../decomp.h"

/* Validates a side/index pair and checks whether it differs from the state stored in param1. */
GAME_FN(0x57b7d0, CDECLCALL, uint32_t, sub_57b7d0_57b7d0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xff;
    uint32_t idx = (param_2 >> 8) & 0xff;
    uint32_t table_index;
    uint32_t table_value;

    if (idx >= 5)
        return 0;

    if (((*(uint8_t *)(param_1 + 2)) & 1) == side)
        return 0;

    table_index = idx * 0x24 + (side & 1) * 0x351;
    table_value = (&GAME_VAR(uint32_t, 0x00a55d74))[table_index];
    if ((table_value & 0xfff) == 0)
        return 0;

    if (CALL_CDECL(0x56c510, side, idx) == 0)
        return 0;

    return ((uint16_t)param_2 != *(uint16_t *)(param_1 + 0x10)) ? 1 : 0;
}
