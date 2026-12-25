#include "../types/phase_buttons.h"

/* the names have all come in and the buttons have glowed long enough */
GAME_FN(0x4812b0, THISCALL, uint32_t, PhaseButtons_IsAnimating, (PhaseButtons *self)) {
    if (self->reveal >= 0x200 && self->glow >= 0x80) {
        return 0;
    }
    return 1;
}
