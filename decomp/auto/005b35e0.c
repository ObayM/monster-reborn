#include "../decomp.h"

GAME_FN(0x5b35e0, CDECLCALL, uint32_t, sub_5b35e0, (uint16_t *card, uint32_t arg2)) {
    if (arg2 == 0) {
        return 0;
    }
    if (CALL(Card_TestCallbacks, card, 1u - (FIELD(uint8_t, card, 2) & 1)) == 0) {
        return 0;
    }
    return CALL(sub_5b3480, card, arg2);
}
