#include "../types/deck_card_info.h"

/* Shows a card and puts the text scroll bar back to the top. */
GAME_FN(0x46ef70, THISCALL, uint32_t, DeckCardInfo_SetCard, (DeckCardInfo *self, uint32_t card)) {
    self->info.card = card;
    self->scroll.value = 0;
    return card;
}
