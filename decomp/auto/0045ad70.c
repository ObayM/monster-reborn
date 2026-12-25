#include "../types/surface.h"

/* Draws through virtual slot 0x14 with a 0-255 level expanded to an RGB shade and its inverse. */
GAME_FN(0x45ad70, THISCALL, uint32_t, Surface_DrawLevel14,
        (Surface *self, uint32_t a, uint32_t b, uint32_t c, uint32_t level,
         uint32_t d, uint32_t e, uint32_t f)) {
    uint32_t shade = level & 0xff;
    uint32_t shade_rgb = (shade << 16) | (shade << 8) | shade;
    uint32_t inverse = 0xff - shade;
    uint32_t inverse_rgb = (inverse << 16) | (inverse << 8) | inverse;

    return CALL_THIS(*(uint32_t *)(self->vtbl + 0x14), self,
                     a, b, c, inverse_rgb, shade_rgb, d, e, f);
}
