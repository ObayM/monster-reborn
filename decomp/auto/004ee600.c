#include "../decomp.h"

/* replaces the green bits 5..10 of a 565 word with bits 2..7 of param */
GAME_FN(0x4ee600, FASTCALL, void, Pixel565_SetGreen, (uint16_t *self, uint32_t edx_unused, uint32_t param)) {
    (void)edx_unused;
    *self = (uint16_t)(((param & 0xfc) << 3) | (*self & 0xf81f));
}
