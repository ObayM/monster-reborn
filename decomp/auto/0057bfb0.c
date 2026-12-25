#include "../decomp.h"

/* checks a side/indexed table entry, its flags, and whether its type resolves to 4 */
GAME_FN(0x57bfb0, CDECLCALL, uint32_t, sub_57bfb0, (uint8_t *param1, uint32_t param2)) {
    const uint8_t *table = (const uint8_t *)&GAME_VAR(uint8_t, Place_Card);
    uint32_t side = param2 & 0xffu;
    uint32_t idx = (param2 >> 8) & 0xffu;
    uint32_t flag = side & 1u;
    uint32_t offset = idx * 0x90u + flag * 0xd44u;
    uint32_t value = *(const uint16_t *)(table + offset) & 0xfffu;
    uint32_t r;

    if (idx >= 5u)
        return 0;
    if (value == 0)
        return 0;

    if (CALL(Monster_IgnoresSpells, side, idx) != 0)
        return 0;

    if (side != 1u - (param1[2] & 1u))
        return 0;

    if ((table[offset + 6] & 2u) == 0)
        return 0;

    r = CALL(Card_Level, value);
    return ((r & 0xffffu) == 4u) ? 1u : 0u;
}
