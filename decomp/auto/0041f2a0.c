#include "../types/card_view.h"

/* Flags the picture as needing to be drawn again */
GAME_FN(0x41f2a0, THISCALL, uint32_t, CardPicture_MarkDirty, (CardPicture *self)) {
    self->dirty = 1;
    return 0;
}
