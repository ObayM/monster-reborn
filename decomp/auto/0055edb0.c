#include "../types/sound.h"

/* computes (bytes_per_second * progress) / 1000 and forwards it to a stdcall method on the buffer */
GAME_FN(0x55edb0, THISCALL, uint32_t, Sound_SetProgress, (Sound *self, uint32_t progress)) {
    void *buffer = (void *)self->buffer;
    if (!buffer) return 0xffffffff;

    uint32_t bytes_per_second = self->bytes_per_second;
    if (!bytes_per_second) return 0xffffffff;

    uint32_t prod = bytes_per_second * progress;
    uint32_t position = (uint32_t)(((uint64_t)prod * 0x10624dd3ULL) >> 38);
    void *vtbl = *(void **)buffer;
    return CALL_STD(FIELD(uint32_t, vtbl, 0x34), buffer, position);
}
