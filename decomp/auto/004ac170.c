#include "../types/surface.h"

/* remembers the chosen pixel, samples it and caches it in this surface's own pixel format */
GAME_FN(0x4ac170, THISCALL, uint32_t, Surface_SetKeyFromPixel, (Surface *self, uint32_t x, uint32_t y)) {
    self->key_y = y;
    self->key_from_pixel = 1;
    self->key_x = x;

    uint32_t pixel = CALL(Surface_GetPixel, self, x, y);
    pixel = CALL(Surface_PackColor, self, pixel);

    if (pixel == 0xffffffff) {
        return 0xffffffff;
    }
    self->key_pixel = pixel;
    return 0;
}
