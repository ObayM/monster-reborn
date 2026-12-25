#include "../decomp.h"

/* updates the green field of a 555 word from the low bits of param */
GAME_FN(0x4ee5e0, THISCALL, void, Pixel555_SetGreen, (uint16_t *self, uint32_t param)) {
    *self = (uint16_t)(((param & 0xfc) << 2) | (*self & 0x7c1f));
}
