#include "../decomp.h"

/* 0 normal, 1 effect, 2 fusion, 3 ritual, 7 spell, 8 trap, 9 other */
GAME_FN(0x402740, CDECLCALL, uint32_t, Card_Frame, (uint32_t param_1)) {
    uint32_t a = CALL(Card_Kind, param_1) & 0xffff;
    if (a == 0x776) {
        return 3;
    }
    if (a > 0x776 && a <= 0x778) {
        return 1;
    }
    uint32_t b = CALL(Card_Type, param_1) & 0xffff;
    if (b == 0x15) {
        return 8;
    }
    if (b == 0x16) {
        return 7;
    }
    if (b == 0x17) {
        return 9;
    }
    return (CALL(CardProp_Get, param_1) >> 0x12) & 3;
}
