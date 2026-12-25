#include "../types/card_pile.h"

/* the flipping animation: the card turns over, so its facing is toggled */
GAME_FN(0x43c750, THISCALL, uint32_t, Pile_StartFlip, (Pile *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t out = CALL(CardView_GetSpot, self, (uint16_t *)(frame + 6));
    uint16_t spot = *(uint16_t *)out;

    self->mode = PILE_FLIP;
    *(uint16_t *)(frame + 8) = spot;
    uint16_t upper = *(uint16_t *)(frame + 0xa);
    self->timer = 0;

    uint32_t both = ((uint32_t)upper << 16) | (uint32_t)spot;
    uint32_t inverted = ~both;
    uint32_t flipped = ((inverted ^ both) & 0x7fffu) ^ inverted;

    *(uint16_t *)(frame + 8) = (uint16_t)flipped;
    return CALL(CardView_MoveTo, self, (uint16_t *)(frame + 8));
}
