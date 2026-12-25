#include "../types/sound.h"

/* play position of the sound's buffer in milliseconds, or -1 */
GAME_FN(0x55ed40, THISCALL, uint32_t, Sound_GetProgress, (Sound *self)) {
    void *buffer = (void *)self->buffer;
    if (!buffer) return 0xffffffff;

    uint32_t bytes_per_second = self->bytes_per_second;
    if (!bytes_per_second) return 0xffffffff;

    uint32_t play, write;
    void *vtbl = *(void **)buffer;
    if (CALL_STD(FIELD(uint32_t, vtbl, 0x10), buffer, &play, &write)) return 0xffffffff;

    return (uint32_t)((uint64_t)play * 1000 / bytes_per_second);
}
