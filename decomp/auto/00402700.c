#include "../types/duel.h"

/* 1 counter, 2 field, 3 equip, 4 continuous, 5 quick-play, 6 ritual */
GAME_FN(0x402700, CDECLCALL, uint32_t, Card_SpellIcon, (uint32_t kind)) {
    uint32_t type = CALL(Card_Type, kind) & 0xffff;
    if (type == TYPE_TRAP || type == TYPE_SPELL) {
        return (CALL(CardProp_Get, kind) >> 0x11) & 7;
    }
    return 0;
}
