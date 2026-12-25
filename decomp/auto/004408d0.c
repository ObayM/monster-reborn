#include "../types/card_view.h"
#include "../types/dialogs.h"

/* the dialog can close once both of its cards have stopped moving */
GAME_FN(0x4408d0, THISCALL, uint8_t, PositionDialog_IsIdle, (PositionDialog *self)) {
    for (int i = 0; i < 2; i++) {
        CardView *card = (CardView *)self->cards[i];
        if ((uint8_t)VCALL(card, CARDVIEW_IS_MOVING) != 0)
            return 0;
    }
    return 1;
}
