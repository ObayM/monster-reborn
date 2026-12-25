#include "../decomp.h"

/* checks a per-side/per-index table entry and related game lookups, then returns one flag bit */
GAME_FN(0x57ae20, CDECLCALL, uint32_t, sub_57ae20, (uint16_t *param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xff;
    uint32_t idx = (param_2 >> 8) & 0xff;
    uint32_t entry;

    if (idx >= 5)
        return 0;

    entry = idx * 0x90 + (side & 1) * 0xd44;

    if ((*(uint32_t *)((uint8_t *)Place_Card + entry) & 0xfff) == 0)
        return 0;

    if (CALL(Place_CanBeTargeted, side, idx) == 0)
        return 0;

    if ((CALL(Card_Type, (uint32_t)*param_1) & 0xffff) == 0x16) {
        if (CALL(Monster_IgnoresSpells, side, idx) != 0)
            return 0;
    }

    return (*(uint8_t *)((uint8_t *)Place_Flags + entry) >> 1) & 1;
}
