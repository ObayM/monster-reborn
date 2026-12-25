#include "../decomp.h"

/* Music_GetVolume: asks the sound buffer when there is one, else returns the stored volume */
GAME_FN(0x490ce0, THISCALL, uint32_t, Music_GetVolume, (uint8_t *self))
{
    uint8_t *music = (uint8_t *)self - *(uint32_t *)((uint8_t *)self - 4);
    uint32_t buffer = FIELD(uint32_t, music, -0x18);
    if (buffer == 0)
        return FIELD(uint32_t, music, -0x28);   /* Music.volume */

    uint32_t found = (uint32_t)music;
    uint32_t failed = CALL_STD(*(uint32_t *)(*(uint32_t *)buffer + 0x18), buffer, &found);
    return failed ? 0 : found;
}
