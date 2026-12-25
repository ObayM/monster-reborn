#include "../decomp.h"

/* replaces the red bits 10..14 of a 555 word with the top 5 bits of param, keeping the low 10 bits */
GAME_FN(0x4ee5c0, THISCALL, uint32_t, Pixel555_SetRed, (uint16_t *self, uint32_t param)) {
    uint16_t old = *self;
    *self = (uint16_t)(((param & 0xf8) << 7) | (old & 0x3ff));
    return old & 0x3ff;
}
