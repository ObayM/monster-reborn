#include "../types/phase_buttons.h"

/* whether a phase name is on screen */
GAME_FN(0x480b10, THISCALL, uint32_t, PhaseName_IsShown, (PhaseName *self)) {
    return self->phase != -1;
}
