#include "../decomp.h"

/* Music_SetVolume: stores the volume, then forwards it to the sound buffer if there is one */
GAME_FN(0x490d20, THISCALL, uint32_t, Music_SetVolume, (uint8_t *self, uint32_t value)) {
    uint8_t *music = (uint8_t *)self - *(uint32_t *)((uint8_t *)self - 4);
    FIELD(uint32_t, music, -0x28) = value;   /* Music.volume */

    uint32_t buffer = FIELD(uint32_t, music, -0x18);
    if (buffer == 0)
        return 1;

    return CALL_STD(*(uint32_t *)(*(uint32_t *)buffer + 0x3c), buffer, value);
}
