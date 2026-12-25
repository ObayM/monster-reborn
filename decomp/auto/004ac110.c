#include "../types/surface.h"

/* applies the color key, from screen coordinates or from an RGB value, depending on how it was given */
GAME_FN(0x4ac110, THISCALL, uint32_t, Surface_ApplyKeyColor, (Surface *self)) {
    if (self->key_from_pixel != 0) {
        VCALL(self, SURFACE_SET_KEY_FROM_PIXEL, self->key_x, self->key_y);
        return 0;
    }
    VCALL(self, SURFACE_SET_KEY_COLOR, self->key_rgb);
    return 0;
}
