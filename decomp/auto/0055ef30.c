#include "../types/sound.h"

/* sets a sound's looping flag */
GAME_FN(0x55ef30, THISCALL, uint32_t, Sound_SetLooping, (Sound *self, uint32_t value)) {
    self->looping = (uint8_t)value;
    return 0;
}
