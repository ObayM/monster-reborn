#include "../types/direct_input.h"

/* stops all sounds, releases the primary buffer and lets go of the IDirectSound COM object */
GAME_FN(0x4a6c60, THISCALL, uint32_t, DirectSound_Release, (DirectSound *self)) {
    CALL(Sound_StopAll);
    if (self->primary) {
        uint32_t *buffer = (uint32_t *)self->primary;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x8), buffer);
        self->primary = 0;
    }
    if (self->com) {
        uint32_t *com = (uint32_t *)self->com;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 0x18), com, self->window, 1);
    }
    if (self->com) {
        uint32_t *com = (uint32_t *)self->com;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 0x8), com);
        self->com = 0;
    }
    return 0;
}
