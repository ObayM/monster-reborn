#include "../types/duel.h"

/* 1 light, 2 dark, 3 water, 4 fire, 5 earth, 6 wind, 8 spell, 9 trap */
GAME_FN(0x402650, CDECLCALL, uint32_t, Card_Attribute, (uint32_t kind)) {
    switch ((uint16_t)CALL(Card_Type, kind)) {
    case TYPE_TRAP:
        return 9;
    case TYPE_SPELL:
        return 8;
    }
    return CALL(CardProp_Get, kind) >> 0x1d;
}
