#include "../decomp.h"

/* classifies an object by the values returned from its accessors (3, 1, 7, 8, 9, or a 2-bit field) */
GAME_FN(0x402740, CDECLCALL, uint32_t, sub_402740, (uint32_t param_1)) {
    uint32_t a = CALL(Card_GetId, param_1) & 0xffff;
    if (a == 0x776) {
        return 3;
    }
    if (a > 0x776 && a <= 0x778) {
        return 1;
    }
    uint32_t b = CALL(Bits_Get20, param_1) & 0xffff;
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
