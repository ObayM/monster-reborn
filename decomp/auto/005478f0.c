#include "../types/pad.h"

/* forwards to the impl's clear method, if there is an impl */
GAME_FN(0x5478f0, THISCALL, void, Pad_Clear, (Pad *self)) {
    if (self->impl != NULL)
        VCALL(self->impl, PAD_CLEAR);
}
