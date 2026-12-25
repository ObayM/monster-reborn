#include "../types/card_view.h"

/* still moving until the card has arrived and no effect is playing on it */
GAME_FN(0x4188b0, THISCALL, uint32_t, CardView_IsMoving, (CardView *self)) {
    if (self->move_progress == 0x100 && self->effect == 0)
        return 0;
    return 1;
}
