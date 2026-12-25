#include "../types/duel.h"

/* 0 normal, 1 effect, 2 fusion, 3 ritual, 7 spell, 8 trap, 9 other */
GAME_FN(0x402740, CDECLCALL, uint32_t, Card_Frame, (uint32_t kind)) {
    uint32_t id = CALL(Card_Kind, kind) & 0xffff;
    if (id == 0x776) {
        return 3;
    }
    if (id > 0x776 && id <= 0x778) {
        return 1;
    }
    switch (CALL(Card_Type, kind) & 0xffff) {
    case TYPE_TRAP:
        return 8;
    case TYPE_SPELL:
        return 7;
    case 0x17:
        return 9;
    }
    return (CALL(CardProp_Get, kind) >> 0x12) & 3;
}
