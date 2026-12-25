#include "../decomp.h"

/* 1 light, 2 dark, 3 water, 4 fire, 5 earth, 6 wind, 8 spell, 9 trap */
GAME_FN(0x402650, CDECLCALL, uint32_t, Card_Attribute, (uint32_t param_1)) {
    uint32_t id = CALL(Card_Type, param_1) & 0xffff;
    if (id == 0x15) {
        return 9;
    }
    if (id == 0x16) {
        return 8;
    }
    return CALL(CardProp_Get, param_1) >> 0x1d;
}
