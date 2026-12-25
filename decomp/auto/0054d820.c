#include "../pictures.h"
#include "../types/surface.h"

/* Draws a picture centered or by one of its corners. */
GAME_FN(0x54d820, THISCALL, uint32_t, Surface_DrawAt,
        (void *self, void *image, uint32_t x, uint32_t y, uint32_t mode, uint32_t alpha))
{
    if (image == NULL) {
        return 0xffffffffu;
    }

    /* the size call fills these in; they start out as this and the image, as in the original */
    uint32_t width = (uint32_t)self;
    uint32_t height = (uint32_t)image;
    VCALL(image, SURFACE_GET_SIZE, &width, &height);

    switch (mode) {
    case 0:
        x -= (uint32_t)((int32_t)width >> 1);
        y -= (uint32_t)((int32_t)height >> 1);
        break;
    case 1:
        break;
    case 2:
        x -= width;
        break;
    case 3:
        y -= height;
        break;
    case 4:
        x -= width;
        y -= height;
        break;
    default:
        return 0xfffffffeu;
    }

    return DRAW_FADED(self, image, x, y, alpha, 0, 0);
}
