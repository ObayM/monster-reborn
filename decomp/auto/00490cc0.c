#include "../types/music.h"

/* forwards to virtual slot 0x10 of the reader, or 0 if there is none */
GAME_FN(0x490cc0, THISCALL, uint32_t, Music_GetDurationMs, (uint8_t *self)) {
    uint8_t *base = self - *(uint32_t *)(self - 4);
    Music *music = (Music *)(base - 0x6c);
    if (music->reader == 0) {
        return 0;
    }
    return VCALL((void *)music->reader, 0x10);
}
