#include "../types/sound.h"

/* reads the volume of the sound's buffer into the caller's slot, 0 if the buffer is missing or the call fails */
GAME_FN(0x55ed10, THISCALL, uint32_t, Sound_GetVolume, (Sound *self)) {
    uint32_t *out = (uint32_t *)guest_frame();
    *out = (uint32_t)self;
    uint32_t buffer = self->buffer;
    if (buffer == 0) return 1;
    uint32_t vtable = *(uint32_t *)buffer;
    uint32_t r = CALL_THIS(*(uint32_t *)(vtable + 0x18), vtable, buffer, (uint32_t)out);
    return r == 0 ? *out : 0;
}
