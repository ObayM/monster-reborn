#include "../types/sound.h"

/* sets the volume of the sound's DirectSound buffer */
GAME_FN(0x55ecf0, THISCALL, uint32_t, Sound_SetVolume, (Sound *self, uint32_t volume)) {
    void *buffer = (void *)self->buffer;
    if (!buffer) return 1;
    void *vtbl = *(void **)buffer;
    return CALL_STD(FIELD(uint32_t, vtbl, 0x3c), buffer, volume);
}
