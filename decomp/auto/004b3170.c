#include "../types/canvas.h"
#include "../types/surface.h"

/* what Blit_ClipSetup works out for one blit */
typedef struct BlitClip {
    uint8_t unscaled;
    int32_t src_left, src_top, src_right, src_bottom;
    int32_t dst_left, dst_top, dst_right, dst_bottom;
    int32_t clip[4];
    int32_t x_error, x_add, x_wrap, x_step;
    int32_t y_error, y_add, y_wrap, y_step;
} BlitClip;

static void Convert8(uint32_t convert, uint32_t dst, uint32_t src) {
    CALL_THIS(convert, dst, src);
    CALL_THIS(convert, dst + 2, src + 4);
    CALL_THIS(convert, dst + 4, src + 8);
    CALL_THIS(convert, dst + 6, src + 12);
    CALL_THIS(convert, dst + 8, src + 16);
    CALL_THIS(convert, dst + 10, src + 20);
    CALL_THIS(convert, dst + 12, src + 24);
    CALL_THIS(convert, dst + 14, src + 28);
}

/* blits the source picture to this surface's 16-bit pixels, converting one pixel at a time through convert */
static void Blit_24To16(uint32_t convert, Surface *self, CanvasRef *source, int32_t x, int32_t y, int32_t *from,
                        int32_t *size, int32_t *clip_rect) {
    Canvas *canvas = source->canvas;
    BlitClip clip;
    if (CALL(Blit_ClipSetup, &self->ready, &canvas->ready, x, y, &clip, from, size, clip_rect) != 0)
        return;

    int32_t width = clip.dst_right - clip.dst_left;
    int32_t height = clip.dst_bottom - clip.dst_top;
    uint32_t src_pitch = canvas->locked_pitch;
    uint32_t dst_pitch = self->pitch;
    uint32_t src = clip.src_top * src_pitch + clip.src_left * 4 + (uint32_t)canvas->locked_pixels;
    uint32_t dst = clip.dst_top * dst_pitch + (uint32_t)self->pixels + clip.dst_left * 2;

    if (clip.unscaled) {
        int32_t blocks = width >> 3;
        int32_t rest = width & 7;
        uint32_t src_skip = src_pitch + (clip.src_left - clip.src_right + (uint32_t)rest) * 4;
        uint32_t dst_skip = dst_pitch + ((uint32_t)rest - (uint32_t)width) * 2;
        if (height <= 0)
            return;
        int32_t rows = height;
        do {
            if (blocks > 0) {
                int32_t n = blocks;
                do {
                    Convert8(convert, dst, src);
                    dst += 16;
                    src += 32;
                } while (--n != 0);
            }
            if (rest > 0) {
                uint32_t d = dst, s = src;
                int32_t n = rest;
                do {
                    CALL_THIS(convert, d, s);
                    s += 4;
                    d += 2;
                } while (--n != 0);
            }
            dst += dst_skip;
            src += src_skip;
        } while (--rows != 0);
    } else {
        int32_t y_error = clip.y_error;
        uint32_t src_step = clip.x_step * 4;
        uint32_t row_step = src_pitch * clip.y_step;
        if (height <= 0)
            return;
        int32_t rows = height;
        do {
            y_error += clip.y_add;
            if (y_error >= 0) {
                src += src_pitch;
                y_error -= clip.y_wrap;
            }
            uint32_t row_start = src;
            if (width > 0) {
                int32_t x_error = clip.x_error;
                uint32_t d = dst;
                int32_t n = width;
                do {
                    x_error += clip.x_add;
                    if (x_error >= 0) {
                        src += 4;
                        x_error -= clip.x_wrap;
                    }
                    CALL_THIS(convert, d, src);
                    src += src_step;
                    d += 2;
                } while (--n != 0);
            }
            dst += dst_pitch;
            src = row_start + row_step;
        } while (--rows != 0);
    }
}

/* a whole-format blitter; how is whatever it takes in front of the target */
#define BLIT(blitter, how) CALL(blitter, 0, &source->canvas->ready, how, &self->ready, 0, x, y, from, size, clip_rect)

GAME_FN(0x4b3170, THISCALL, uint32_t, Blit_DispatchByMode, (Surface *self, CanvasRef *source, int32_t x, int32_t y,
        int32_t *from, int32_t *size, int32_t *clip_rect)) {
    if (!source->canvas->ready)
        return 1;
    if (CALL(Surface_Lock, self) != 0)
        return 1;

    switch (self->format) {
    case PIXELS_565:
        Blit_24To16(AT_Pixel565_From24, self, source, x, y, from, size, clip_rect);
        break;
    case PIXELS_555:
        Blit_24To16(AT_Pixel555_From24, self, source, x, y, from, size, clip_rect);
        break;
    case PIXELS_RGB24:
        BLIT(Blit_0x4b89f0, ((uint32_t)&self->ready & 0xff000000) | ((uint32_t)self & 0xffffff));
        break;
    case PIXELS_BGR24:
        BLIT(Blit_0x4b8d40, ((uint32_t)&self->ready & 0xff000000) | ((uint32_t)self & 0xffffff));
        break;
    case PIXELS_RGB32:
        BLIT(Blit_0x4ba020, 0);
        break;
    case PIXELS_BGR32:
        BLIT(Blit_0x4c0940, 0);
        break;
    case PIXELS_ALPHA565:
        if ((uint8_t)VCALL(source, SURFACE_HAS_ALPHA))
            BLIT(Blit_0x4c0d10, 0);
        else
            BLIT(Blit_0x4c6870, 0);
        break;
    case PIXELS_ALPHA555:
        if ((uint8_t)VCALL(source, SURFACE_HAS_ALPHA))
            BLIT(Blit_0x4ad0e0, 0);
        else
            BLIT(Blit_0x4c6cb0, 0);
        break;
    case PIXELS_RGBA32:
        if ((uint8_t)VCALL(source, SURFACE_HAS_ALPHA))
            BLIT(Blit_0x4ba020, 0);
        else
            BLIT(Blit_0x4b9090, 0);
        break;
    case PIXELS_BGRA32:
        if ((uint8_t)VCALL(source, SURFACE_HAS_ALPHA))
            BLIT(Blit_0x4ad580, 0);
        else
            BLIT(Blit_0x4c70f0, 0);
        break;
    }

    CALL(Surface_Unlock, self);
    return 0;
}
