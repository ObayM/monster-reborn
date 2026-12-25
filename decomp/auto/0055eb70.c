#include "../types/sound.h"

/* fades the volume toward -10000 while a timer runs, then stops and rewinds the buffer and restores the volume */
GAME_FN(0x55eb70, THISCALL, uint32_t, Sound_FadeOutAndRewind, (Sound *self))
{
    if ((VCALL(self, SOUND_IS_PLAYING) & 0xffu) == 0)
        return 0;

    int32_t volume = (int32_t)VCALL(self, SOUND_GET_VOLUME);
    int32_t step = (int32_t)((uint32_t)volume + 10000u) / 25;

    uint8_t *timer = (uint8_t *)guest_frame() + 4;
    CALL(Timer_Construct, timer);
    CALL(Timer_Reset, timer);

    int32_t elapsed = 0;
    do {
        VCALL(self, SOUND_SET_VOLUME, (uint32_t)volume - (uint32_t)elapsed * (uint32_t)step);
        elapsed = (int32_t)CALL(Timer_GetElapsed, timer);
    } while (elapsed < 25);

    VCALL(self, SOUND_SET_VOLUME, 0xffffd8f0u);  /* -10000 */

    uint32_t buffer = self->buffer;
    uint32_t vtbl = *(uint32_t *)buffer;
    CALL_THIS(FIELD(uint32_t, vtbl, 0x48), vtbl, buffer);  /* Stop */

    VCALL(self, SOUND_SET_VOLUME, (uint32_t)volume);

    buffer = self->buffer;
    CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x34), buffer, 0);  /* SetCurrentPosition(0) */

    CALL(Timer_Destroy, timer);
    return 0;
}
