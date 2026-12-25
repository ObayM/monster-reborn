#include "../decomp.h"

/* validates a side/index pair, then tests a 12-bit field in a lookup table */
GAME_FN(0x57a930, CDECLCALL, uint32_t, sub_57a930, (uint32_t param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xff;
    uint32_t idx = (param_2 >> 8) & 0xff;

    if (idx >= 5)
        return 0;

    if (CALL(Place_CanBeTargeted, side, idx) == 0)
        return 0;

    uint32_t table_index = idx * 0x24u + (side & 1u) * 0x351u;
    uint32_t value = ((uint32_t *)&GAME_VAR(uint32_t, Place_Card))[table_index];
    return (value & 0xfffu) != 0;
}
