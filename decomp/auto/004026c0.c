#include "../decomp.h"

GAME_FN(0x4026c0, CDECLCALL, uint32_t, Card_Level, (uint32_t value)) {
    uint32_t t = CALL(Card_Type, value) & 0xffff;
    if (t >= 0x15) {
        if (t <= 0x17) {
            return 0;
        }
        if (t == 0x18) {
            return 10;
        }
    }
    return (CALL(CardProp_Get, value) >> 0x19) & 0xf;
}
