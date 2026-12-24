#include "../decomp.h"

/* tests a card's callbacks with the flag from its byte at 0x2 and checks the result is greater than 1 */
GAME_FN(0x5b4b30, CDECLCALL, uint32_t, Card_TestFlag_5b4b30, (uint8_t *card)) {
    uint32_t sel = card[2] & 1;
    int32_t r = (int32_t)CALL_CDECL(0x59dd20, card, sel);
    return (uint32_t)(r > 1);
}
