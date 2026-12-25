#include "../decomp.h"

/* tests a card's callbacks for the current selection state, then delegates the remaining work */
GAME_FN(0x5b35a0, CDECLCALL, uint32_t, Card_TestAndApply, (uint16_t *card, uint32_t arg)) {
    if (arg == 0) {
        return 0;
    }
    if (CALL(Card_TestCallbacks, card, (uint32_t)(((uint8_t *)card)[2] & 1)) == 0) {
        return 0;
    }
    return CALL(sub_5b3480, card, arg);
}
