#include "../cards.h"

/* 2 if the card's owner has at least two that fit and the other player at least one, else 0 */
GAME_FN(0x5806c0, CDECLCALL, int32_t, Card_TestBothCallbacks_5806c0, (uint8_t *card)) {
    if ((int)CALL_CDECL(0x59dd20, card, OWNER(card)) < 2) return 0;
    return (int)CALL_CDECL(0x59dd20, card, 1 - OWNER(card)) >= 1 ? 2 : 0;
}
