#include "../types/music.h"

GAME_FN(0x491010, THISCALL, uint32_t, Music_GetStartMs, (uint8_t *self)) {
    /* the vtordisp displacement for the secondary base sits at this-4 */
    Music *object = (Music *)(self - FIELD(uint32_t, self, -4) - 0x6c);
    return object->start_ms;
}
