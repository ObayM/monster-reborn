#include "../decomp.h"

/* looks up a card location from a bitfield and posts a card event */
GAME_FN(0x575fe0, CDECLCALL, uint32_t, sub_575fe0, (uint32_t param_1, uint32_t *param_2, uint32_t param_3)) {
    uint32_t v0 = *param_2;
    CALL(Card_FindLocation, ((v0 >> 12) & 1) + ((v0 >> 24) & 0x7f) * 2);

    uint8_t p1 = (uint8_t)param_1 & 1;
    uint32_t a4 = (param_3 != 0) ? 1u : 0u;
    uint32_t a3 = (param_3 & 0xffff0000u) | (uint32_t)p1 | 0x11eu;

    uint32_t v1 = *param_2;
    uint32_t hi = (((v1 >> 24) & 0x7f) << 1) + ((v1 >> 12) & 1);
    uint8_t al = p1 | 0x1c;
    uint32_t a2 = ((hi & 0xff) << 8) | (uint32_t)al;

    return CALL(Event_Post_5b9170, 0x8e, a2, a3, a4);
}
