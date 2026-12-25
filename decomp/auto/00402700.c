#include "../decomp.h"

/* 1 counter, 2 field, 3 equip, 4 continuous, 5 quick-play, 6 ritual */
GAME_FN(0x402700, CDECLCALL, uint32_t, Card_SpellIcon, (uint32_t param_1)) {
    uint32_t t = CALL(Card_Type, param_1) & 0xffff;
    if (t >= 0x15 && t <= 0x16) {
        uint32_t v = CALL(CardProp_Get, param_1);
        return (v >> 0x11) & 7;
    }
    return 0;
}
