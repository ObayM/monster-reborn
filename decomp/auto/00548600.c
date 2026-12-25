#include "../types/pad.h"

/* clears the whole button state */
GAME_FN(0x548600, THISCALL, uint32_t, PadDevice_Clear, (Buttons *self)) {
    uint32_t *word = (uint32_t *)self->down;
    for (uint32_t i = 0; i < sizeof(self->down) / 4; i++) {
        *word++ = 0;
    }
    return 0;
}
