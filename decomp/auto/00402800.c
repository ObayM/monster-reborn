#include "../decomp.h"

GAME_FN(0x402800, CDECLCALL, uint32_t, Card_Defense, (uint32_t param_1)) {
    uint32_t t = CALL(Card_Type, param_1) & 0xffff;
    if (t >= 0x15) {
        if (t <= 0x17) {
            return 0;
        }
        if (t == 0x18) {
            return 4000;
        }
    }
    return (CALL(CardProp_Get, param_1) & 0x1ff) * 10;
}
