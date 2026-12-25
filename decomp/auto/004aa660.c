#include "../types/surface.h"

/* Reads the pixel at (x, y) as a 24-bit color, 0xffffffff when outside the clip rectangle */
GAME_FN(0x4aa660, THISCALL, uint32_t, Surface_GetPixel, (Surface *self, int32_t x, int32_t y)) {
    if (CALL(Surface_Lock, self) != 0) {
        return 0;
    }
    if (x < 0 || y < 0 || x >= self->clip_right || y >= self->clip_bottom) {
        CALL(Surface_Unlock, self);
        return 0xffffffffu;
    }

    uint32_t format = self->format;
    uint8_t *row = self->pixels + (uint32_t)(self->pitch * y);
    uint32_t pixel = 0;
    uint8_t *p;
    uint32_t v;

    switch (format) {
    case PIXELS_565:
    case PIXELS_ALPHA565:
        p = row + (uint32_t)x * (format == PIXELS_565 ? 2u : 4u);
        v = *(uint16_t *)p;
        pixel = ((((v >> 3) & 0xfc) | (((v << 3) & 0xff) << 8)) << 8) | ((v >> 8) & 0xf8);
        break;
    case PIXELS_555:
    case PIXELS_ALPHA555:
        p = row + (uint32_t)x * (format == PIXELS_555 ? 2u : 4u);
        v = *(uint16_t *)p;
        pixel = ((((v >> 2) & 0xf8) | (((v << 3) & 0xff) << 8)) << 8) | ((v >> 7) & 0xf8);
        break;
    case PIXELS_RGB24:
        p = row + (uint32_t)x * 3u;
        pixel = ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | p[2];
        break;
    case PIXELS_BGR24:
        p = row + (uint32_t)x * 3u;
        pixel = ((uint32_t)p[2] << 16) | ((uint32_t)p[1] << 8) | p[0];
        break;
    case PIXELS_RGB32:
        p = row + (uint32_t)x * 4u;
        pixel = ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | p[2];
        break;
    case PIXELS_RGBA32:
        p = row + (uint32_t)x * 4u;
        pixel = ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | p[2];
        break;
    case PIXELS_BGR32:
    case PIXELS_BGRA32:
        p = row + (uint32_t)x * 4u;
        pixel = ((uint32_t)p[2] << 16) | ((uint32_t)p[1] << 8) | p[0];
        break;
    default:
        pixel = 0;
        break;
    }

    CALL(Surface_Unlock, self);
    return pixel;
}
