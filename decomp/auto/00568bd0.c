#include "../types/duel.h"

/* cards that can only be special summoned need to have been once */
GAME_FN(0x568bd0, CDECLCALL, uint32_t, Card_CanBeRevived, (Card *card)) {
    if (CALL(Card_IsSpecialSummonOnly, card->word & 0xfff) != 0) {
        return card->was_summoned;
    }
    return 1;
}
