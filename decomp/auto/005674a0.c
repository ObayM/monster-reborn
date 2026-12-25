#include "../types/duel.h"

/* forgets how the card got where it is */
GAME_FN(0x5674a0, CDECLCALL, void, Card_ForgetHistory, (Card *card)) {
    card->word &= 0xff07bfff;
}
