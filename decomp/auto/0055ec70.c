#include "../types/sound.h"

/* counts a pending delay toward zero and, once it runs out while the buffer plays, stops it */
GAME_FN(0x55ec70, THISCALL, uint32_t, Sound_Restart, (Sound *self)) {
    int32_t delay = self->delay;
    self->delay = delay + (delay > 0 ? 1 : delay < 0 ? -1 : 0);

    if ((VCALL(self, SOUND_IS_PLAYING) & 0xff) == 0)
        return 0;

    self->delay = 1;

    uint32_t buffer = self->buffer;
    uint32_t vtbl = *(uint32_t *)buffer;
    return CALL_THIS(FIELD(uint32_t, vtbl, 0x48), vtbl, buffer);
}
