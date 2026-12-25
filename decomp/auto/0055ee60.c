#include "../types/sound.h"

/* play position of the sound's buffer in bytes, or -1 */
GAME_FN(0x55ee60, THISCALL, uint32_t, Sound_GetPlayPosition, (Sound *self)) {
    void *buffer = (void *)self->buffer;
    if (!buffer || !self->bytes_per_second) return 0xffffffff;

    uint32_t play, write;
    void *vtbl = *(void **)buffer;
    if (CALL_STD(FIELD(uint32_t, vtbl, 0x10), buffer, &play, &write)) return 0xffffffff;
    return play;
}
