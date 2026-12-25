#include "../decomp.h"

/* returns a byte from the object behind this, found through the signed displacement stored at this-4 */
GAME_FN(0x491070, THISCALL, uint8_t, Music_IsLooping, (uint8_t *self, uint32_t ignored)) {
    (void)ignored;
    uint8_t *base = self - *(int32_t *)(self - 4);
    return *(uint8_t *)(base - 0x57);
}
