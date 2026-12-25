#include "../decomp.h"

GAME_FN(0x585e40, CDECLCALL, uint32_t, Run_NeedleWorm, (uint8_t *obj)) {
    uint32_t result = (uint32_t)obj;

    if ((obj[4] & 4) == 0) {
        uint32_t bit = obj[2] & 1;
        result = CALL(Deck_DiscardTop, 1 - bit, 5, 1);
    }

    return result & 0xffff0000u;
}
