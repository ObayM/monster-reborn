#include "../decomp.h"

/* sets bits 3..7 of a 16-bit packed field from the low byte of the argument */
GAME_FN(0x4ee600, FASTCALL, void, Pixel565_SetGreen, (uint16_t *self, uint32_t edx_unused, uint32_t param)) {
    (void)edx_unused;
    *self = (uint16_t)(((param & 0xfc) << 3) | (*self & 0xf81f));
}
