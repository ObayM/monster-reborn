#include "../decomp.h"

/* returns a byte from a base-adjusted object using the signed displacement stored at this-4 */
GAME_FN(0x491070, THISCALL, uint8_t, Music_IsLooping, (uint8_t *self, uint32_t ignored)) {
    uint32_t base = (uint32_t)self - (uint32_t)*(int32_t *)(self - 4);
    (void)ignored;
    return *(uint8_t *)(base - 0x57);
}
