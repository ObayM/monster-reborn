#include "../decomp.h"

GAME_FN(0x56d5c0, CDECLCALL, uint32_t, Monster_CountEquips, (uint32_t param_1, uint32_t param_2)) {
    uint32_t result = 0;
    uint32_t table_off = (param_1 & 1u) * 0xd44u + param_2 * 0x90u;
    uint32_t count = GAME_VAR(uint16_t, ADDR(Place_LinkCount) + table_off);
    uint32_t i;

    for (i = 0; i < count; ++i) {
        uint32_t entry_off = table_off + i * 2u;
        uint8_t kind = (uint8_t)(GAME_VAR(uint8_t, ADDR(Place_LinkKind) + entry_off) & 0x0fu);
        uint16_t w = GAME_VAR(uint16_t, ADDR(Place_LinkFrom) + entry_off);

        if (kind == 1u || kind == 4u || kind == 5u) {
            uint32_t bit = (uint32_t)w & 1u;
            uint32_t hi = ((uint32_t)w >> 8) & 0xffu;
            uint32_t check_off = bit * 0xd44u + hi * 0x90u;

            if ((GAME_VAR(uint32_t, ADDR(Place_Card) + check_off) & 0xfffu) != 0) {
                result++;
            }
        }
    }

    return result;
}
