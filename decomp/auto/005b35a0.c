#include "../decomp.h"

/* tests a card's callbacks for the current selection state, then delegates the remaining work */
GAME_FN(0x5b35a0, CDECLCALL, uint32_t, Card_TestAndApply_5b35a0, (uint16_t *card, uint32_t arg)) {
    if (arg == 0) {
        return 0;
    }
    if (CALL_CDECL(0x59dd20, card, (uint32_t)(((uint8_t *)card)[2] & 1)) == 0) {
        return 0;
    }
    return CALL_CDECL(0x5b3480, card, arg);
}
