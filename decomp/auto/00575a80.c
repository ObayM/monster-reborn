#include "../decomp.h"

/* Posts event 0x8e with parameters derived from the caller's flags and state word */
GAME_FN(0x575a80, CDECLCALL, uint32_t, sub_575a80, (uint32_t param_1, uint32_t *param_2, uint32_t param_3)) {
    uint32_t v = *param_2;
    uint32_t bit12 = (v >> 12) & 1u;

    uint32_t tableIndex = bit12 * 0x351u;
    uint8_t tableByte = *(uint8_t *)(Player_BanishedCount + tableIndex * 4u);

    uint32_t p3 = ((uint32_t)tableByte << 8) | (bit12 | 0x1eu);

    uint32_t high = (((v >> 24) & 0x7fu) << 1) & 0xffu;
    high = (high + bit12) & 0xffu;

    uint32_t p2 = (high << 8) | ((((uint32_t)param_1 & 1u) | 0x16u));

    return CALL(Event_Post_5b9170, 0x8eu, p2, p3, param_3);
}
