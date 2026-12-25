#include "../types/surface.h"

/* Turns an RGB color into this surface's pixel format. */
GAME_FN(0x4aa8d0, THISCALL, uint32_t, Surface_PackColor, (Surface *self, uint32_t color)) {
    if (color == 0xffffffffu)
        return 0xffffffffu;

    uint32_t r = color & 0xff;
    uint32_t g = (color >> 8) & 0xff;
    uint32_t b = (color >> 16) & 0xff;

    switch (self->format) {
    case PIXELS_PALETTE:
        return color;
    case PIXELS_565:
    case PIXELS_ALPHA565: {
        uint32_t packed = (((g & 0xfc) | ((r & 0xf8) << 5)) << 3) & 0xffff;
        return packed | (b >> 3);
    }
    case PIXELS_555:
    case PIXELS_ALPHA555: {
        uint32_t packed = (((g & 0xf8) | ((r & 0xf8) << 5)) << 2) & 0xffff;
        return packed | (b >> 3);
    }
    case PIXELS_RGB24:
    case PIXELS_RGB32:
    case PIXELS_RGBA32:
        return (r << 16) | (g << 8) | b;
    case PIXELS_BGR24:
    case PIXELS_BGR32:
    case PIXELS_BGRA32:
        return color & 0xffffff;
    default:
        return 0xffffffff;
    }
}
