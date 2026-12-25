#include "../types/sound.h"

GAME_FN(0x55e080, THISCALL, uint8_t, Sound_IsLooping, (Sound *self)) {
    return self->looping;
}
