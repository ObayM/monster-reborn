#include "../types/surface.h"

/* probes the format-dependent pixel value at (x, y), comparing it with the stored key or returning packed bits */
GAME_FN(0x4aaa50, THISCALL, uint32_t, Surface_GetPixelOpacity, (Surface *self, int32_t x, int32_t y)) {
    uint32_t pitch;
    uint32_t row;
    uint32_t format;
    uint32_t result;
    uint8_t *pixel;

    if (CALL(Surface_Lock, self) != 0) {
        return 0;
    }

    if (x < 0 || y < 0 ||
        x >= self->clip_right ||
        y >= self->clip_bottom) {
        CALL(Surface_Unlock, self);
        return 0;
    }

    pitch = (uint32_t)self->pitch;
    row = (uint32_t)self->pixels + pitch * (uint32_t)y;
    format = self->format;

    switch (format) {
    case PIXELS_565:
    case PIXELS_555:
        pixel = (uint8_t *)(row + (uint32_t)x * 2u);
        result = *(uint16_t *)pixel;
        result = (result != self->key_pixel) ? 0xffu : 0u;
        CALL(Surface_Unlock, self);
        return result;

    case PIXELS_RGB24:
    case PIXELS_BGR24:
        pixel = (uint8_t *)(row + (uint32_t)x * 3u);
        result = *(uint32_t *)pixel & 0xffffffu;
        result = (result != self->key_pixel) ? 0xffu : 0u;
        CALL(Surface_Unlock, self);
        return result;

    case PIXELS_RGB32:
    case PIXELS_BGR32:
        pixel = (uint8_t *)(row + (uint32_t)x * 4u);
        result = *(uint32_t *)pixel;
        result = (result != self->key_pixel) ? 0xffu : 0u;
        CALL(Surface_Unlock, self);
        return result;

    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555:
        pixel = (uint8_t *)(row + 2u + (uint32_t)x * 4u);
        result = (uint32_t)*pixel << 4;
        CALL(Surface_Unlock, self);
        return result;

    case PIXELS_RGBA32:
    case PIXELS_BGRA32:
        pixel = (uint8_t *)(row + 3u + (uint32_t)x * 4u);
        result = *pixel;
        CALL(Surface_Unlock, self);
        return result;

    default:
        CALL(Surface_Unlock, self);
        return 0xffu;
    }
}
