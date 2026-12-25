#include "../types/duel.h"
#include "../types/duel_field.h"
#include "../types/game.h"

/* Shows a card's details after the cursor rests on it. */
GAME_FN(0x44dbc0, THISCALL, void, DuelField_UpdateHover, (DuelField *self)) {
    struct {
        CardSpot spot;
        uint16_t unused;
        int32_t x;
        int32_t y;
    } *mouse = (void *)guest_frame();

    Cursor_CardObject = 0;
    CardView_HoverGlow = 0;

    VCALL(&((Game *)self->game)->mouse, 4, &mouse->x, &mouse->y);

    if (!self->popup.obj || !(uint8_t)VCALL(self->popup.obj, 0x14))
        CALL(CardViews_HitTest, &self->cards, mouse->x, mouse->y);

    CardView *card = (CardView *)Cursor_CardObject;
    if (!card)
        return;

    if (mouse->x == self->cursor_x && mouse->y == self->cursor_y) {
        if (self->hover_frames++ == 3) {
            uint16_t word = *(uint16_t *)CALL(CardView_GetSpot, card, &mouse->spot);
            mouse->spot.word = word;
            /* only the player's own cards and face up ones are named */
            uint8_t low = (uint8_t)word;
            if ((((Duel_Seats ^ low) & 1) == 0 && (low & 0x3e) != PLACE_DECK << 1) ||
                (FIELD(uint32_t, mouse, 0) & 0x8000))
                VCALL(self->card_panel, 0x24, card->card);
            else
                VCALL(self->card_panel, 0x24, 0);
        }
    } else {
        self->hover_frames = 0;
    }
    self->cursor_x = mouse->x;
    self->cursor_y = mouse->y;
}
