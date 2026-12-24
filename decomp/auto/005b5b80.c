#include "../decomp.h"

/* returns true when the card's callback test reports no match */
GAME_FN(0x5b5b80, CDECLCALL, int32_t, Card_HasNoCallbacks_5b5b80, (uint16_t *card)) {
    uint32_t sel = ((uint8_t *)card)[2] & 1u;
    int32_t found = (int32_t)CALL_CDECL(0x59dd20, card, sel);
    return found == 0;
}
