#include "../decomp.h"

/* Stores a value into a field of an object after adjusting the pointer by the offset at this[-4]. */
GAME_FN(0x490ff0, THISCALL, uint32_t, Music_SetStartMs, (uint8_t *self, uint32_t value)) {
    uint32_t base = (uint32_t)(uintptr_t)self - *(uint32_t *)(self - 4);
    *(uint32_t *)(uintptr_t)(base - 0x54u) = value;
    return value;
}
