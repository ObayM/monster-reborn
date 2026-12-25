#include "../decomp.h"

GAME_FN(0x4027b0, CDECLCALL, uint32_t, Card_Attack, (uint32_t value)) {
    uint32_t t = CALL(Card_Type, value) & 0xffff;
    if ((int32_t)t >= 0x15) {
        if ((int32_t)t <= 0x17) {
            return 0;
        }
        if (t == 0x18) {
            return 4000;
        }
    }
    uint32_t r = CALL(CardProp_Get, value);
    return ((r >> 9) & 0x1ff) * 10;
}
