#include "../cards.h"

/* 2 if the card's owner has at least two that fit and the other player at least one, else 0 */
GAME_FN(0x5806c0, CDECLCALL, int32_t, Card_TestBothCallbacks, (uint8_t *card)) {
    if ((int)CALL(Effect_CountTargetsOf, card, OWNER(card)) < 2) return 0;
    return (int)CALL(Effect_CountTargetsOf, card, 1 - OWNER(card)) >= 1 ? 2 : 0;
}
