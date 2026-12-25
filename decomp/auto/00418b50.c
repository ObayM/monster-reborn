#include "../types/card_view.h"

/* Copies this card's packed spot into *out. */
GAME_FN(0x418b50, THISCALL, uint16_t *, CardView_GetSpot, (CardView *self, uint16_t *out)) {
    *out = self->spot.word;
    return out;
}
