#include "../pixels.h"
#include "../types/surface.h"

/* remembers a fill color in RGB and as this surface's pixel format */
GAME_FN(0x4ac1b0, THISCALL, uint32_t, Surface_SetFillColor, (Surface *self, uint32_t rgb)) {
    if (self->ddraw == 0) {
        return 0xffffffff;
    }
    self->fill_rgb = rgb;
    uint32_t pixel = CALL(Surface_PackColor, self, rgb);
    self->fill_pixel = pixel;
    return pixel == 0xffffffff;
}
