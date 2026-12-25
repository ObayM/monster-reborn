#include "../types/music.h"

/* the vtordisp displacement for the secondary base sits at this-4 */
GAME_FN(0x490ff0, THISCALL, uint32_t, Music_SetStartMs, (uint8_t *self, uint32_t value)) {
    Music *object = (Music *)(self - FIELD(uint32_t, self, -4) - 0x6c);
    object->start_ms = value;
    return value;
}
