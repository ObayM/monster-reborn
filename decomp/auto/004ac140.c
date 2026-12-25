#include "../types/surface.h"

/* converts the key color to this surface's pixel format and stores the pixel */
GAME_FN(0x4ac140, THISCALL, uint32_t, Surface_SetKeyColor, (Surface *self, uint32_t color)) {
    uint32_t pixel;

    self->key_from_pixel = 0;
    self->key_rgb = color;
    pixel = CALL(Surface_PackColor, self, color);
    if (pixel == 0xffffffff) {
        return 0xffffffff;
    }
    self->key_pixel = pixel;
    return 0;
}
