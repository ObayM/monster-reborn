#include "../types/sound.h"

GAME_FN(0x55e0a0, THISCALL, uint32_t, Sound_GetDuration, (Sound *self)) {
    return self->duration_ms;
}
