#include "../types/sound.h"

/* Counts the delay down and starts the sound once it reaches zero */
GAME_FN(0x55ecb0, THISCALL, uint32_t, Sound_TickDelay, (Sound *self)) {
    uint32_t count = self->delay;
    if (count == 0) return 0;
    count -= 1;
    self->delay = count;
    if (count != 0) return 0;
    uint8_t looping = self->looping;
    uint32_t buffer = self->buffer;
    uint32_t fn = *(uint32_t *)(*(uint32_t *)buffer + 0x30);  /* IDirectSoundBuffer::Play */
    if (looping != 0)
        return CALL_STD(fn, buffer, 0, 0, 1);
    return CALL_STD(fn, buffer, 0, 0, 0);
}
