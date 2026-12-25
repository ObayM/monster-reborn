#include "../types/card_pile.h"

/* Animates a card coming to the top, then shows it. */
GAME_FN(0x43c730, THISCALL, uint32_t, Pile_StartNewTop, (Pile *self, uint32_t card)) {
    self->mode = PILE_NEW_TOP;
    self->timer = 0;
    self->new_top = card;
    return card;
}
