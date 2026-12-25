#include "../types/sound.h"

/* lowest bit of the buffer's DirectSound status */
GAME_FN(0x55ec50, THISCALL, uint8_t, Sound_IsPlaying, (Sound *self))
{
    uint32_t status = (uint32_t)self;
    if (!self->buffer)
        return 0;
    CALL_STD(FIELD(uint32_t, FIELD(uint32_t, self->buffer, 0), 0x24), self->buffer, &status);  /* GetStatus */
    return status & 1;
}
