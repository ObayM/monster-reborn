#include "../decomp.h"

/* counts entries in a per-parameter table whose low nibble is 1/4/5 and whose paired word indexes a nonzero 12-bit flag */
GAME_FN(0x56d5c0, CDECLCALL, uint32_t, sub_56d5c0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t result = 0;
    uint32_t table_off = (param_1 & 1u) * 0xd44u + param_2 * 0x90u;
    uint32_t count = GAME_VAR(uint16_t, Place_LinkCount + table_off);
    uint32_t i;

    for (i = 0; i < count; ++i) {
        uint32_t entry_off = table_off + i * 2u;
        uint8_t kind = (uint8_t)(GAME_VAR(uint8_t, Place_LinkKind + entry_off) & 0x0fu);
        uint16_t w = GAME_VAR(uint16_t, Place_LinkFrom + entry_off);

        if (kind == 1u || kind == 4u || kind == 5u) {
            uint32_t bit = (uint32_t)w & 1u;
            uint32_t hi = ((uint32_t)w >> 8) & 0xffu;
            uint32_t check_off = bit * 0xd44u + hi * 0x90u;

            if ((GAME_VAR(uint32_t, Place_Card + check_off) & 0xfffu) != 0) {
                result++;
            }
        }
    }

    return result;
}
