#include "../types/surface.h"

/* Scales the colors of a rectangle down to the given level. */
GAME_FN(0x4f64e0, THISCALL, uint32_t, Surface_FadeRect, (Surface *self, uint32_t level, uint32_t rect)) {
    int32_t clip_buf[4];
    uint8_t *blit;
    if (CALL(Surface_Lock, self) != 0) {
        return 1;
    }
    /* the blitter helpers work on the ready header at self+0xc */
    blit = (uint8_t *)self + 0xc;
    switch (self->format) {
    case PIXELS_565:
    case PIXELS_555: {
        uint32_t fade_fn = (self->format == PIXELS_565) ? AT_Pixel16_ApplyLevel : AT_Pixel555_Fade;
        uint32_t shade = level & 0xff;
        int32_t *clip = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, blit, (uint32_t)(uintptr_t)clip_buf, rect);
        uint32_t pitch = (uint32_t)self->pitch;
        uint8_t *base = (uint8_t *)self->pixels;
        int32_t left = clip[0];
        int32_t top = clip[1];
        int32_t right = clip[2];
        int32_t bottom = clip[3];
        int32_t width = right - left;
        int32_t rest = width & 7;
        int32_t whole = width >> 3;
        if (top < bottom) {
            uint8_t *row = base + (uint32_t)top * pitch + (uint32_t)left * 2u;
            int32_t rows = bottom - top;
            do {
                uint16_t *pixel = (uint16_t *)row;
                int32_t i;
                for (i = whole; i > 0; i--) {
                    int32_t k;
                    for (k = 0; k < 8; k++) {
                        CALL_THIS(fade_fn, pixel + k, shade);
                    }
                    pixel += 8;
                }
                for (i = rest; i > 0; i--) {
                    CALL_THIS(fade_fn, pixel, shade);
                    pixel++;
                }
                row += pitch;
                rows--;
            } while (rows != 0);
        }
        break;
    }
    case PIXELS_RGB24:
        CALL(Surface_FadeRectRgb24, (level & 0xffffff) | (rect & 0xff000000), blit, level & 0xff, rect);
        CALL(Surface_Unlock, self);
        return 0;
    case PIXELS_BGR24:
        CALL(Surface_FadeRectBgr24, (level & 0xffffff) | (rect & 0xff000000), blit, level & 0xff, rect);
        CALL(Surface_Unlock, self);
        return 0;
    case PIXELS_RGB32:
        CALL(Surface_FadeRectRgb32, level, blit, level & 0xff, rect);
        CALL(Surface_Unlock, self);
        return 0;
    case PIXELS_BGR32:
        CALL(Surface_FadeRectBgr32, level, blit, level & 0xff, rect);
        CALL(Surface_Unlock, self);
        return 0;
    case PIXELS_ALPHA565:
        CALL(Surface_FadeRectAlpha565, level, blit, level & 0xff, rect);
        CALL(Surface_Unlock, self);
        return 0;
    case PIXELS_ALPHA555:
        CALL(Surface_FadeRectAlpha555, level, blit, level & 0xff, rect);
        CALL(Surface_Unlock, self);
        return 0;
    case PIXELS_RGBA32:
        CALL(Surface_FadeRectRgba32, level, blit, level & 0xff, rect);
        CALL(Surface_Unlock, self);
        return 0;
    case PIXELS_BGRA32:
        CALL(Surface_FadeRectBgra32, level, blit, level & 0xff, rect);
        CALL(Surface_Unlock, self);
        return 0;
    default:
        break;
    }
    CALL(Surface_Unlock, self);
    return 0;
}
