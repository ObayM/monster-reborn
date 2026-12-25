#include "../types/card_view.h"

/* sets the current card on a CardArt, releasing the old pictures and telling the five refs */
GAME_FN(0x41f0c0, THISCALL, void, CardArt_SetCard, (CardArt *self, int32_t card)) {
    int32_t current = self->card;
    if (current == card) return;

    if (current >= 0) {
        VCALL(CardArt_FullList, 0x0c, current);
        VCALL(CardArt_MiniList, 0x0c, self->card);
    }

    self->card = card;
    VCALL(&self->field_turned[0], 4);
    VCALL(&self->field_turned[1], 4);
    VCALL(&self->field_turned[2], 4);
    VCALL(&self->hand, 4);
    VCALL(&self->hand_turned, 4);
}
