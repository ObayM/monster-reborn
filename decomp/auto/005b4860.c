#include "../decomp.h"

GAME_FN(0x5b4860, CDECLCALL, uint32_t, Card_TestCallbacksWrapped_5b4860, (uint8_t *card)) {
    int32_t r = (int32_t)CALL_CDECL(0x59dd20, card, 1u - (card[2] & 1u));
    return (r > 0) ? 1u : 0u;
}
