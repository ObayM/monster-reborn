#include "../types/sound.h"

/* reads the frequency of the sound's buffer, -1 without a buffer and -2 if the call fails */
GAME_FN(0x55edf0, THISCALL, uint32_t, Sound_GetFrequency, (Sound *self)) {
    uint32_t *out = (uint32_t *)((uint8_t *)guest_frame() + 0);
    *out = (uint32_t)self;
    void *buffer = (void *)self->buffer;
    if (!buffer) return 0xffffffff;

    void *vtbl = *(void **)buffer;
    if (CALL_STD(FIELD(uint32_t, vtbl, 0x20), buffer, out)) return 0xfffffffe;
    return *out;
}
