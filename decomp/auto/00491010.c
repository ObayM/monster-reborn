#include "../decomp.h"

/* returns the dword at -0x54 from this after subtracting the dword stored just before this */
GAME_FN(0x491010, THISCALL, uint32_t, Music_GetStartMs, (uint8_t *self)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    return *(uint32_t *)(self - delta - 0x54);
}
