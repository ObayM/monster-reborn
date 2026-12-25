/* Filling rectangles */
#include "../types/surface.h"

/* fills a rectangle (or runs a per-format draw helper) on a surface, chosen by the pixel format */
GAME_FN(0x4b1160, THISCALL, uint32_t, Surface_FillRect, (uint8_t *self, uint32_t param)) {
    uint32_t rect_buf[4];
    int32_t *rect;
    uint32_t fill;

    if (CALL(Surface_Lock, self) != 0) {
        return 1;
    }

    switch (((Surface *)self)->format) {
    case PIXELS_565:
    case PIXELS_555: {
        uint16_t color16 = FIELD(uint16_t, self, 0x70);
        uint32_t color32 = ((uint32_t)color16 << 16) | color16;
        int32_t left, top, right, bottom, width, chunks, rest, words, rows, pitch;
        int32_t left_odd, tail_odd;
        uint8_t *base, *row, *p;
        rect = (int32_t *)CALL(Canvas_ClipRect, self + 0xc, rect_buf, param);
        pitch = ((Surface *)self)->pitch;
        base = ((Surface *)self)->pixels;
        left = rect[0]; top = rect[1]; right = rect[2]; bottom = rect[3];
        width = right - left;
        left_odd = left & 1;
        if (left_odd) width--;
        chunks = width >> 3;
        rest = width & 7;
        tail_odd = rest & 1;
        words = rest >> 1;
        if (top < bottom) {
            rows = bottom - top;
            row = base + top * pitch + left * 2;
            do {
                p = row;
                if (left_odd) {
                    FIELD(uint16_t, p, 0) = color16;
                    p += 2;
                }
                if (chunks > 0) {
                    int32_t k = chunks;
                    do {
                        FIELD(uint32_t, p, 0) = color32;
                        FIELD(uint32_t, p, 4) = color32;
                        FIELD(uint32_t, p, 8) = color32;
                        FIELD(uint32_t, p, 12) = color32;
                        p += 16;
                        k--;
                    } while (k != 0);
                }
                if (words > 0) {
                    int32_t k;
                    for (k = 0; k < words; k++) {
                        FIELD(uint32_t, p, k * 4) = color32;
                    }
                    p += words * 4;
                }
                if (tail_odd) {
                    FIELD(uint16_t, p, 0) = color16;
                }
                row += pitch;
                rows--;
            } while (rows != 0);
        }
        break;
    }
    case PIXELS_RGB24: {
        uint8_t src[4] = {0, 0, 0, 0};
        uint8_t col[4] = {0, 0, 0, 0};
        int32_t left, top, right, bottom, chunks, rest, rows, pitch;
        uint8_t *base, *row, *p;
        fill = ((Surface *)self)->fill_pixel;
        src[0] = (uint8_t)fill;
        src[1] = (uint8_t)(fill >> 8);
        src[2] = (uint8_t)(fill >> 16);
        CALL(Pixel24_Copy, col, src);
        rect = (int32_t *)CALL(Canvas_ClipRect, self + 0xc, rect_buf, param);
        pitch = ((Surface *)self)->pitch;
        base = ((Surface *)self)->pixels;
        left = rect[0]; top = rect[1]; right = rect[2]; bottom = rect[3];
        chunks = (right - left) >> 3;
        rest = (right - left) & 7;
        if (top < bottom) {
            rows = bottom - top;
            row = base + top * pitch + left * 3;
            do {
                p = row;
                if (chunks > 0) {
                    int32_t k = chunks;
                    do {
                        CALL(Pixel24_Copy, p, col);
                        CALL(Pixel24_Copy, p + 3, col);
                        CALL(Pixel24_Copy, p + 6, col);
                        CALL(Pixel24_Copy, p + 9, col);
                        CALL(Pixel24_Copy, p + 12, col);
                        CALL(Pixel24_Copy, p + 15, col);
                        CALL(Pixel24_Copy, p + 18, col);
                        CALL(Pixel24_Copy, p + 21, col);
                        p += 24;
                        k--;
                    } while (k != 0);
                }
                if (rest > 0) {
                    int32_t k = rest;
                    do {
                        CALL(Pixel24_Copy, p, col);
                        p += 3;
                        k--;
                    } while (k != 0);
                }
                row += pitch;
                rows--;
            } while (rows != 0);
        }
        break;
    }
    case PIXELS_BGR24: {
        uint8_t src[4] = {0, 0, 0, 0};
        uint8_t col[4] = {0, 0, 0, 0};
        uint32_t packed, color24;
        fill = ((Surface *)self)->fill_pixel;
        src[0] = (uint8_t)fill;
        src[1] = (uint8_t)(fill >> 8);
        src[2] = (uint8_t)(fill >> 16);
        CALL(Pixel24_CopyBytewise, col, src);
        packed = (param & 0xffffffu) | (((uint32_t)(uintptr_t)(self + 0xc)) & 0xff000000u);
        color24 = (uint32_t)col[0] | ((uint32_t)col[1] << 8) | ((uint32_t)col[2] << 16);
        CALL(Surface_FillRect24, packed, self + 0xc, color24, param);
        break;
    }
    case PIXELS_RGB32:
    case PIXELS_BGR32:
        CALL(Surface_FillRect32, param, self + 0xc, ((Surface *)self)->fill_pixel, param);
        break;
    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555: {
        uint8_t src[4] = {0, 0, 0, 0};
        uint32_t color;   /* Pixel16A_Copy copies three bytes, the fourth stays unset */
        fill = FIELD(uint16_t, self, 0x70);
        src[0] = (uint8_t)fill;
        src[1] = (uint8_t)(fill >> 8);
        CALL(Pixel16A_Copy, &color, src);
        CALL(Surface_FillRect24In32, param, self + 0xc, color, param);
        break;
    }
    case PIXELS_RGBA32:
    case PIXELS_BGRA32:
        fill = ((Surface *)self)->fill_pixel & 0xffffffu;
        CALL(Surface_FillRect32, param, self + 0xc, fill, param);
        break;
    default:
        break;
    }

    CALL(Surface_Unlock, self);
    return 0;
}

/* fills a clipped rectangle of a surface with a repeating 24-bit RGB color */
GAME_FN(0x4c2a30, CDECLCALL, uint32_t, Surface_FillRect24,
        (uint32_t unused, uint8_t *surface, uint32_t color, int32_t *clipRect))
{
    int32_t rect[4];
    int32_t *clip = (int32_t *)CALL(Canvas_ClipRect, surface, rect, clipRect);

    int32_t left = clip[0];
    int32_t pitch = FIELD(int32_t, surface, 8);
    uint32_t pixels = FIELD(uint32_t, surface, 4);
    int32_t top = clip[1];
    int32_t right = clip[2];
    uint32_t width = (uint32_t)right - (uint32_t)left;
    int32_t bottom = clip[3];
    uint32_t extra = width & 7u;
    int32_t groups = (int32_t)((width >> 3) |
                               ((width & 0x80000000u) ? 0xE0000000u : 0u));

    if (top < bottom) {
        uint8_t blue = (uint8_t)color;
        uint8_t green = (uint8_t)(color >> 8);
        uint8_t red = (uint8_t)(color >> 16);

        uint32_t row_addr = pixels
                          + (uint32_t)top * (uint32_t)pitch
                          + 3u * (uint32_t)left;
        uint32_t rows = (uint32_t)bottom - (uint32_t)top;

        while (rows != 0) {
            uint8_t *p = (uint8_t *)(uintptr_t)row_addr;

            if (groups > 0) {
                for (int32_t i = 0; i < groups; ++i) {
                    for (int k = 0; k < 8; ++k) {
                        p[0] = blue;
                        p[1] = green;
                        p[2] = red;
                        p += 3;
                    }
                }
            }

            if (extra != 0) {
                for (uint32_t i = 0; i < extra; ++i) {
                    p[0] = blue;
                    p[1] = green;
                    p[2] = red;
                    p += 3;
                }
            }

            row_addr += (uint32_t)pitch;
            --rows;
        }
    }

    return 0;
}

/* fill a rectangle on a 32-bit-stride surface, writing the low 3 bytes of each pixel from a color */
GAME_FN(0x4c2b30, CDECLCALL, uint32_t, Surface_FillRect24In32,
        (uint32_t unused, uint8_t *surface, uint32_t color, int32_t *clipRect))
{
    int32_t rect[4];
    int32_t *clip = (int32_t *)CALL(Canvas_ClipRect, surface, rect, clipRect);
    int32_t left = clip[0];
    int32_t top = clip[1];
    int32_t width = clip[2] - left;
    int32_t bottom = clip[3];
    int32_t pitch = FIELD(int32_t, surface, 8);
    int32_t groups = width >> 3;
    int32_t rest = width & 7;
    uint16_t low = (uint16_t)color;
    uint8_t high = (uint8_t)(color >> 16);

    if (top >= bottom)
        return 0;

    uint8_t *row = FIELD(uint8_t *, surface, 4) + top * pitch + left * 4;

    for (int32_t y = top; y < bottom; ++y) {
        uint8_t *p = row;
        for (int32_t i = 0; i < groups; ++i) {
            for (int k = 0; k < 8; ++k) {
                *(uint16_t *)(p + k * 4) = low;
                p[k * 4 + 2] = high;
            }
            p += 0x20;
        }
        for (int32_t i = 0; i < rest; ++i) {
            *(uint16_t *)p = low;
            p[2] = high;
            p += 4;
        }
        row += pitch;
    }
    return 0;
}

/* fills a clamped rectangle of a surface with a constant value */
typedef struct FillRect32Surface {
    uint32_t unknown0;   /* 0x00 */
    uint32_t *pixels;    /* 0x04 */
    int32_t stride;      /* 0x08 */
} FillRect32Surface;
_Static_assert(offsetof(FillRect32Surface, pixels) == 4 && offsetof(FillRect32Surface, stride) == 8, "Surface");

GAME_FN(0x4c2c20, CDECLCALL, uint32_t, Surface_FillRect32, (uint32_t unused, FillRect32Surface *surf, uint32_t value, int32_t *clipIn)) {
    int32_t rect[4];
    uint32_t *clip = (uint32_t *)(uintptr_t)CALL(Canvas_ClipRect, surf, rect, clipIn);
    int32_t left = (int32_t)clip[0];
    int32_t top = (int32_t)clip[1];
    int32_t right = (int32_t)clip[2];
    int32_t bottom = (int32_t)clip[3];
    int32_t stride = surf->stride;
    uint32_t *pixels = surf->pixels;
    uint32_t width = (uint32_t)right - (uint32_t)left;
    int32_t chunks = (int32_t)width >> 3;
    uint32_t rest = width & 7;
    uint32_t rows;
    uint32_t row;

    if (top >= bottom) {
        return 0;
    }
    rows = (uint32_t)bottom - (uint32_t)top;
    row = (uint32_t)(uintptr_t)pixels + (uint32_t)top * (uint32_t)stride + ((uint32_t)left << 2);
    do {
        uint32_t *p = (uint32_t *)(uintptr_t)row;
        if (chunks > 0) {
            int32_t n = chunks;
            do {
                p[0] = value;
                p[1] = value;
                p[2] = value;
                p[3] = value;
                p[4] = value;
                p[5] = value;
                p[6] = value;
                p[7] = value;
                p += 8;
            } while (--n != 0);
        }
        for (uint32_t i = rest; i != 0; i--) {
            *p++ = value;
        }
        row += (uint32_t)stride;
    } while (--rows != 0);
    return 0;
}

/* the part of the original's frame the mosaic uses */
typedef struct MosaicFrame {
    uint8_t unused_00[0x3c];
    uint8_t pixel[3];
    uint8_t unused_3f[0x5c - 0x3f];
    int32_t clipped[4];
} MosaicFrame;

/* the volatile accesses keep this a pixel by pixel loop */
static void FillBlock16(uint32_t corner, int32_t width, int32_t height, int32_t pitch) {
    uint16_t value = *(volatile uint16_t *)corner;
    if (height > 0) {
        uint32_t row = corner;
        int32_t rows = height;
        do {
            if (width > 0) {
                uint32_t pixel = row;
                int32_t cols = width;
                do {
                    *(volatile uint16_t *)pixel = value;
                    pixel += 2;
                } while (--cols != 0);
            }
            row += pitch;
        } while (--rows != 0);
    }
}

/* turns a rectangle of the surface into blocks of step by step pixels */
GAME_FN(0x4cc3d0, THISCALL, uint32_t, Surface_Mosaic, (Surface *self, int32_t step, int32_t *rect)) {
    if (step == 0)
        return 1;
    if (CALL(Surface_Lock, self) != 0)
        return 1;

    MosaicFrame *frame = (MosaicFrame *)guest_frame();

    switch (self->format) {
    case PIXELS_565:
    case PIXELS_555: {
        int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, &self->ready, frame->clipped, rect);
        int32_t left = bounds[0], top = bounds[1], right = bounds[2], bottom = bounds[3];
        int32_t pitch = self->pitch;
        uint8_t *pixels = self->pixels;

        if (top < bottom) {
            uint32_t row_offset = top * pitch;
            int32_t height_left = bottom - top;
            for (int32_t y = top; y < bottom; y += step) {
                int32_t block_h = y + step > bottom ? height_left : step;
                uint32_t corner = (uint32_t)pixels + row_offset + left * 2;
                int32_t width_left = right - left;
                for (int32_t x = left; x < right; x += step) {
                    int32_t block_w = x + step > right ? width_left : step;
                    FillBlock16(corner, block_w, block_h, pitch);
                    width_left -= step;
                    corner += step * 2;
                }
                height_left -= step;
                row_offset += pitch * step;
            }
        }
        break;
    }

    case PIXELS_RGB24: {
        int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, &self->ready, frame->clipped, rect);
        int32_t left = bounds[0], top = bounds[1], right = bounds[2], bottom = bounds[3];
        int32_t pitch = self->pitch;
        uint8_t *pixels = self->pixels;

        if (top < bottom) {
            uint32_t row_offset = top * pitch;
            int32_t height_left = bottom - top;
            for (int32_t y = top; y < bottom; y += step) {
                int32_t block_h = y + step > bottom ? height_left : step;
                uint32_t corner = (uint32_t)pixels + row_offset + left * 3;
                int32_t width_left = right - left;
                for (int32_t x = left; x < right; x += step) {
                    int32_t block_w = x + step > right ? width_left : step;
                    CALL(Pixel24_Copy, frame->pixel, corner);
                    if (block_h > 0) {
                        uint32_t row = corner;
                        int32_t rows = block_h;
                        do {
                            if (block_w > 0) {
                                uint32_t pixel = row;
                                int32_t cols = block_w;
                                do {
                                    CALL(Pixel24_Copy, pixel, frame->pixel);
                                    pixel += 3;
                                } while (--cols != 0);
                            }
                            row += pitch;
                        } while (--rows != 0);
                    }
                    width_left -= step;
                    corner += step * 3;
                }
                height_left -= step;
                row_offset += pitch * step;
            }
        }
        break;
    }

    case PIXELS_BGR24:
        CALL(Surface_MosaicRect24, (uint32_t)rect & 0xffffff, &self->ready, step, rect);
        break;

    case PIXELS_RGB32:
    case PIXELS_BGR32:
    case PIXELS_RGBA32:
    case PIXELS_BGRA32:
        CALL(Surface_MosaicRect32, rect, &self->ready, step, rect);
        break;

    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555:
        CALL(Surface_MosaicRect24In32, rect, &self->ready, step, rect);
        break;

    default:
        break;
    }

    CALL(Surface_Unlock, self);
    return 0;
}

/* inverts a part of the surface, whichever kind of pixels it has. 0 if it worked */
static void invert_pixels_16(uint8_t *surface, uint32_t part, uint16_t bits)
{
    int32_t clipped[4];     /* left, top, right, bottom */
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, surface, &clipped, part);
    int width = rect[2] - rect[0];
    int pitch = FIELD(int32_t, surface, 8);
    uint8_t *row = FIELD(uint8_t *, surface, 4) + rect[1] * pitch + rect[0] * 2;
    if (width < 0) width &= 7;
    for (int y = rect[3] - rect[1]; y > 0; y--, row += pitch)
        for (int x = 0; x < width; x++) ((uint16_t *)row)[x] ^= bits;
}

GAME_FN(0x4cc9c0, THISCALL, uint32_t, Surface_InvertRect, (Surface *self, uint32_t part))
{
    if (CALL(Surface_Lock, self)) return 1;
    uint8_t *blit = (uint8_t *)self + 0xc;
    switch (self->format) {
    case PIXELS_565: invert_pixels_16(blit, part, 0xffff); break;
    case PIXELS_555: invert_pixels_16(blit, part, 0x7fff); break;
    case PIXELS_RGB24:
    case PIXELS_BGR24:
        /* three bytes that aren't used */
        CALL(Surface_InvertRect24, (part & 0xffffff) | ((uint32_t)(uintptr_t)blit & 0xff000000), blit, part, part);
        break;
    case PIXELS_RGB32:
    case PIXELS_BGR32: CALL(Surface_InvertRect24In32, part, blit, part, part); break;
    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555: CALL(Surface_InvertRect16A, part, blit, part, part); break;
    case PIXELS_RGBA32:
    case PIXELS_BGRA32: CALL(Surface_InvertRect32, part, blit, part, part); break;
    }
    CALL(Surface_Unlock, self);
    return 0;
}

/* the pixel buffer the drawing routines are handed, a Surface from 0x0c on */
typedef struct LockedPixels {
    uint8_t ready;
    uint8_t *pixels;
    int32_t pitch;
} LockedPixels;

static void FillBlock(uint32_t corner, int32_t width, int32_t height, int32_t pitch, uint8_t c0, uint8_t c1,
                      uint8_t c2) {
    if (height > 0) {
        uint32_t row = corner;
        int32_t rows = height;
        do {
            if (width > 0) {
                uint32_t dst = row;
                int32_t cols = width;
                do {
                    uint8_t *pixel = (uint8_t *)dst;
                    pixel[1] = c1;
                    pixel[0] = c0;
                    pixel[2] = c2;
                    dst += 3;
                } while (--cols != 0);
            }
            row += pitch;
        } while (--rows != 0);
    }
}

/* Fills step-spaced blocks of a 24-bit surface with the color at each block's origin. */
GAME_FN(0x4e6520, CDECLCALL, uint32_t, Surface_MosaicRect24,
        (uint32_t unused, LockedPixels *surface, int32_t step, int32_t *area)) {
    int32_t clipped[4];
    int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, surface, clipped, area);
    int32_t pitch = surface->pitch;
    int32_t left = bounds[0], top = bounds[1], right = bounds[2], bottom = bounds[3];
    uint32_t pixels = (uint32_t)surface->pixels;

    uint32_t row_offset = top * pitch;
    int32_t height_left = bottom - top;
    for (int32_t y = top; y < bottom; y += step) {
        int32_t block_h = y + step <= bottom ? step : height_left;
        int32_t width_left = right - left;
        uint32_t corner = pixels + row_offset + left * 3;
        for (int32_t x = left; x < right; x += step) {
            int32_t block_w = x + step <= right ? step : width_left;
            uint8_t *pixel = (uint8_t *)corner;
            uint8_t c1 = pixel[1];
            uint8_t c0 = pixel[0];
            uint8_t c2 = pixel[2];
            FillBlock(corner, block_w, block_h, pitch, c0, c1, c2);
            width_left -= step;
            corner += step * 3;
        }
        height_left -= step;
        row_offset += pitch * step;
    }
    return 0;
}

/* fills step-sized blocks of a surface with the top-left pixel of each block inside a clamped rectangle */
typedef struct MosaicSurface MosaicSurface;

struct MosaicSurface {
    uint32_t field_00; /* 0x00 */
    uint8_t *pixels;   /* 0x04 */
    int32_t stride;    /* 0x08 */
};
_Static_assert(offsetof(MosaicSurface, pixels) == 4 && offsetof(MosaicSurface, stride) == 8, "MosaicSurface");

GAME_FN(0x4e66a0, CDECLCALL, int32_t, Surface_MosaicRect32, (uint32_t unused, MosaicSurface *surface, int32_t step, int32_t *rect)) {
    int32_t clipped[4];
    int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, surface, clipped, rect);

    int32_t stride = surface->stride;
    int32_t left = bounds[0];
    int32_t top = bounds[1];
    int32_t right = bounds[2];
    int32_t bottom = bounds[3];
    uint32_t base = (uint32_t)surface->pixels;

    if (top >= bottom) {
        return 0;
    }

    uint32_t row_offset = (uint32_t)top * (uint32_t)stride;
    int32_t rows_left = bottom - top;
    uint32_t stride_step = (uint32_t)stride * (uint32_t)step;
    int32_t y = top;

    do {
        y += step;
        int32_t block_h = (y > bottom) ? rows_left : step;

        if (left < right) {
            int32_t cols_left = right - left;
            uint32_t block = base + row_offset + (uint32_t)left * 4u;
            int32_t x = left;

            do {
                x += step;
                int32_t block_w = (x > right) ? cols_left : step;
                uint32_t pixel = *(uint32_t *)block;

                if (block_h > 0) {
                    uint32_t row = block;
                    int32_t rows = block_h;
                    do {
                        if (block_w > 0) {
                            uint32_t dst = row;
                            int32_t cols = block_w;
                            do {
                                *(uint32_t *)dst = pixel;
                                dst += 4u;
                            } while (--cols != 0);
                        }
                        row += (uint32_t)stride;
                    } while (--rows != 0);
                }

                cols_left -= step;
                block += (uint32_t)step * 4u;
            } while (x < right);
        }

        rows_left -= step;
        row_offset += stride_step;
    } while (y < bottom);

    return 0;
}

/* Fills the clamped region of a 4-byte-stride surface with step-sized blocks, replicating each block's top-left 3-byte pixel value. */
GAME_FN(0x4e6800, CDECLCALL, int32_t, Surface_MosaicRect24In32,
        (uint32_t unused_param, uint8_t *surface, int32_t step, int32_t *in_rect))
{
    int32_t out_rect[4];
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, surface, out_rect, in_rect);
    int32_t pitch = FIELD(int32_t, surface, 8);
    uint8_t *pixels = FIELD(uint8_t *, surface, 4);
    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];

    if (top >= bottom) {
        return 0;
    }

    int32_t row_offset = top * pitch;
    int32_t pitch_step = pitch * step;
    int32_t rows_left = bottom - top;
    int32_t y = top;

    for (;;) {
        y += step;

        int32_t block_height = rows_left;
        if (y <= bottom) {
            block_height = step;
        }

        if (left < right) {
            int32_t x = left;
            uint8_t *block = pixels + row_offset + left * 4;
            int32_t columns_left = right - left;

            for (;;) {
                x += step;

                int32_t block_width = columns_left;
                if (x <= right) {
                    block_width = step;
                }

                uint16_t color_low = *(uint16_t *)block;
                uint8_t color_high = block[2];

                if (block_height > 0) {
                    uint8_t *row = block;
                    int32_t rows = block_height;
                    do {
                        if (block_width > 0) {
                            uint8_t *pixel = row;
                            int32_t count = block_width;
                            do {
                                *(uint16_t *)pixel = color_low;
                                pixel[2] = color_high;
                                pixel += 4;
                                count--;
                            } while (count != 0);
                        }
                        row += pitch;
                        rows--;
                    } while (rows != 0);
                }

                block += step * 4;
                columns_left -= step;

                if (x < right) {
                    continue;
                }
                break;
            }
        }

        rows_left -= step;
        row_offset += pitch_step;

        if (y < bottom) {
            continue;
        }
        break;
    }

    return 0;
}

/* Inverts 24-bit RGB pixels inside a clamped rectangle of a strided surface. */
static void InvertPixel24(uint8_t *p) {
    uint32_t color = (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16);
    color = (~color) & 0xffffffu;
    p[0] = (uint8_t)color;
    p[1] = (uint8_t)(color >> 8);
    p[2] = (uint8_t)(color >> 16);
}

GAME_FN(0x4e6980, CDECLCALL, uint32_t, Surface_InvertRect24,
        (uint32_t unused_param, uint8_t *surface, uint32_t unused_param2, int32_t *in_rect)) {
    int32_t rect[4];
    int32_t *clamped;
    int32_t pitch;
    int32_t left, top, right, bottom, width, groups, rem;
    uint32_t pixels, row, rows;

    clamped = (int32_t *)CALL(Canvas_ClipRect, surface, rect, in_rect);

    left = clamped[0];
    pitch = FIELD(int32_t, surface, 8);
    pixels = FIELD(uint32_t, surface, 4);
    top = clamped[1];
    right = clamped[2];
    width = (int32_t)((uint32_t)right - (uint32_t)left);
    bottom = clamped[3];

    groups = width >> 3;
    rem = width & 7;

    if (top >= bottom) return 0;

    row = pixels + (uint32_t)top * (uint32_t)pitch + (uint32_t)left * 3u;
    rows = (uint32_t)bottom - (uint32_t)top;
    do {
        uint8_t *p = (uint8_t *)row;
        if (groups > 0) {
            int32_t g = groups;
            do {
                InvertPixel24(p);
                InvertPixel24(p + 3);
                InvertPixel24(p + 6);
                InvertPixel24(p + 9);
                InvertPixel24(p + 12);
                InvertPixel24(p + 15);
                InvertPixel24(p + 18);
                InvertPixel24(p + 21);
                p += 24;
                g--;
            } while (g != 0);
        }
        if (rem > 0) {
            int32_t r = rem;
            do {
                InvertPixel24(p);
                p += 3;
                r--;
            } while (r != 0);
        }
        row += (uint32_t)pitch;
        rows--;
    } while (rows != 0);

    return 0;
}

/* XORs the 24-bit color words in a clamped rectangle of a strided surface with 0xFFFFFF. */
GAME_FN(0x4e6ae0, CDECLCALL, uint32_t, Surface_InvertRect24In32,
        (uint32_t unused0, uint8_t *self, uint32_t unused2, int32_t *in_rect)) {
    int32_t rect[4];
    uint32_t ret = CALL(Canvas_ClipRect, self, rect, in_rect);
    int32_t *clipped = (int32_t *)ret;

    int32_t x0 = clipped[0];
    uint32_t stride = FIELD(uint32_t, self, 0x8);
    uint32_t base = FIELD(uint32_t, self, 0x4);
    int32_t y0 = clipped[1];
    int32_t x1 = clipped[2];
    int32_t width = (int32_t)((uint32_t)x1 - (uint32_t)x0);
    int32_t y1 = clipped[3];

    int32_t blocks = width >> 3;
    int32_t remainder = width & 7;

    if (y0 >= y1) {
        return 0;
    }

    uint32_t rows = (uint32_t)y1 - (uint32_t)y0;
    uint32_t addr = base + (uint32_t)y0 * stride + ((uint32_t)x0 << 2);

    do {
        uint32_t *p = (uint32_t *)addr;

        for (int32_t block = blocks; block > 0; --block) {
            p[0] ^= 0x00ffffffu;
            p[1] ^= 0x00ffffffu;
            p[2] ^= 0x00ffffffu;
            p[3] ^= 0x00ffffffu;
            p[4] ^= 0x00ffffffu;
            p[5] ^= 0x00ffffffu;
            p[6] ^= 0x00ffffffu;
            p[7] ^= 0x00ffffffu;
            p += 8;
        }

        for (int32_t left = remainder; left > 0; --left) {
            *p ^= 0x00ffffffu;
            ++p;
        }

        addr += stride;
    } while (--rows != 0);

    return 0;
}

typedef struct Surface4e6b80 Surface4e6b80;

struct Surface4e6b80 {
    uint32_t unknown_00; /* 0x00 */
    uint8_t *base;       /* 0x04 */
    int32_t stride;      /* 0x08 */
};
_Static_assert(offsetof(Surface4e6b80, base) == 4 && offsetof(Surface4e6b80, stride) == 8, "Surface4e6b80");

/* Inverts each pixel's low 16-bit word and sets its third byte to 0x0f over the clipped rectangle. */
GAME_FN(0x4e6b80, CDECLCALL, uint32_t, Surface_InvertRect16A,
        (uint32_t unused1, Surface4e6b80 *surface, uint32_t unused3, int32_t *in_rect)) {
    int32_t rect[4];
    int32_t *r;
    int32_t x0, y0, y1, width, groups, rem;
    int32_t stride;
    uint8_t *base;

    r = (int32_t *)CALL(Canvas_ClipRect, surface, rect, in_rect);
    x0 = r[0];
    stride = surface->stride;
    base = surface->base;
    y0 = r[1];
    width = (int32_t)((uint32_t)r[2] - (uint32_t)x0);
    y1 = r[3];
    groups = width >> 3;
    rem = width & 7;

    if (y0 < y1) {
        uint32_t rows = (uint32_t)y1 - (uint32_t)y0;
        uint8_t *row = (uint8_t *)((uint32_t)(uintptr_t)base
                                   + (uint32_t)y0 * (uint32_t)stride
                                   + ((uint32_t)x0 << 2));
        do {
            uint8_t *p = row;
            int32_t i, k;
            for (i = 0; i < groups; i++) {
                for (k = 0; k < 8; k++) {
                    uint16_t w = *(uint16_t *)(void *)p;
                    *(uint16_t *)(void *)p = (uint16_t)~w;
                    p[2] = 0x0f;
                    p += 4;
                }
            }
            for (i = 0; i < rem; i++) {
                uint16_t w = *(uint16_t *)(void *)p;
                *(uint16_t *)(void *)p = (uint16_t)~w;
                p[2] = 0x0f;
                p += 4;
            }
            row = (uint8_t *)((uint32_t)(uintptr_t)row + (uint32_t)stride);
            rows--;
        } while (rows != 0);
    }
    return 0;
}

typedef struct BitmapSurface {
    uint32_t unknown; /* 0x00 */
    uint32_t pixels;  /* 0x04 */
    int32_t stride;   /* 0x08 */
} BitmapSurface;
_Static_assert(offsetof(BitmapSurface, pixels) == 4 &&
               offsetof(BitmapSurface, stride) == 8,
               "BitmapSurface");

/* Inverts the low 24 bits of each pixel in a clipped rectangle of a bitmap surface. */
GAME_FN(0x4e6ca0, CDECLCALL, int32_t, Surface_InvertRect32,
        (uint32_t unused0, BitmapSurface *surface, uint32_t unused2, int32_t *clip))
{
    int32_t rect_buf[4];
    int32_t *rect = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, (uint8_t *)surface, rect_buf, clip);

    int32_t left = rect[0];
    uint32_t stride = (uint32_t)surface->stride;
    uint32_t base = surface->pixels;
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];

    if (top >= bottom) {
        return 0;
    }

    uint32_t width = (uint32_t)right - (uint32_t)left;
    int32_t blocks = (int32_t)((width >> 3) |
                               ((width & 0x80000000u) ? 0xE0000000u : 0u));
    uint32_t tail = width & 7u;
    uint32_t rows = (uint32_t)bottom - (uint32_t)top;

    uint32_t row_addr = base + (uint32_t)top * stride + (uint32_t)left * 4u;

    do {
        uint32_t *pixel = (uint32_t *)(uintptr_t)row_addr;

        if (blocks > 0) {
            int32_t n = blocks;
            do {
                pixel[0] = ~pixel[0] & 0xffffffu;
                pixel[1] = ~pixel[1] & 0xffffffu;
                pixel[2] = ~pixel[2] & 0xffffffu;
                pixel[3] = ~pixel[3] & 0xffffffu;
                pixel[4] = ~pixel[4] & 0xffffffu;
                pixel[5] = ~pixel[5] & 0xffffffu;
                pixel[6] = ~pixel[6] & 0xffffffu;
                pixel[7] = ~pixel[7] & 0xffffffu;
                pixel += 8;
            } while (--n != 0);
        }

        if (tail != 0) {
            uint32_t n = tail;
            do {
                *pixel = ~*pixel & 0xffffffu;
                ++pixel;
            } while (--n != 0);
        }

        row_addr += stride;
        --rows;
    } while (rows != 0);

    return 0;
}

/* the 16-bit canvas this blend draws on; only the fields it touches are known */
typedef struct {
    uint32_t vtbl;              /* 0x00 */
    uint8_t *pixels;            /* 0x04 */
    int32_t pitch;              /* 0x08 */
} Canvas555;

/* the fixed lighten blend for one 32-bit word (two 555 pixels) */
static uint32_t lighten_555_32(uint32_t pixels, uint32_t color) {
    uint32_t t = (((pixels ^ color) & 0x7bde7bdeu) + (pixels & color) * 2u) >> 5;
    t &= 0x4210421u;
    t = (t + 0x3def3defu) ^ 0x3def3defu;
    return ((pixels - t) + color) | t;
}

/* the same blend for one 555 pixel */
static uint16_t lighten_555_16(uint16_t pixels, uint16_t color) {
    uint32_t wide_pixels = pixels, wide_color = color;
    uint32_t t = (((wide_pixels ^ wide_color) & 0x7bdeu) + (wide_pixels & wide_color) * 2u) >> 5;
    t &= 0x421u;
    t = (t + 0x3defu) ^ 0x3defu;
    return (uint16_t)(((wide_pixels - t) + wide_color) | t);
}

/* applies a masked 16-bit color blend to a rectangle of pixels in a surface */
GAME_FN(0x4f6960, CDECLCALL, uint32_t, Surface_LightenRect555,
        (uint32_t unused1, Canvas555 *canvas, uint32_t unused2, uint32_t color16, uint32_t color32,
         int32_t *source_rect)) {
    int32_t rect[4];
    int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, canvas, rect, source_rect);

    uint8_t *pixels = canvas->pixels;
    int32_t pitch = canvas->pitch;
    int32_t left = bounds[0];
    int32_t top = bounds[1];
    int32_t right = bounds[2];
    int32_t bottom = bounds[3];
    if (top >= bottom)
        return 0;

    uint16_t color = (uint16_t)color16;

    /* each row starts with an odd 16-bit pixel when left is odd, then whole 32-bit words,
     * then possibly one trailing 16-bit pixel */
    int32_t aligned = (right - left) - (left & 1);
    int32_t chunks = aligned >> 3;
    int32_t rest = aligned & 7;
    int32_t words = rest >> 1;
    int32_t tail = rest & 1;
    int32_t head = left & 1;

    uint8_t *row = pixels + top * pitch + left * 2;
    for (int32_t y = top; y < bottom; y++) {
        uint16_t *pixel = (uint16_t *)row;
        if (head) {
            *pixel = lighten_555_16(*pixel, color);
            pixel++;
        }
        uint32_t *word = (uint32_t *)pixel;
        for (int32_t i = 0; i < chunks; i++) {
            word[0] = lighten_555_32(word[0], color32);
            word[1] = lighten_555_32(word[1], color32);
            word[2] = lighten_555_32(word[2], color32);
            word[3] = lighten_555_32(word[3], color32);
            word += 4;
        }
        for (int32_t i = 0; i < words; i++) {
            *word = lighten_555_32(*word, color32);
            word++;
        }
        if (tail) {
            *(uint16_t *)word = lighten_555_16(*(uint16_t *)word, color);
        }
        row += pitch;
    }
    return 0;
}

/* adds a colour onto a rectangle of 24-bit pixels using the game's packed-byte carry trick */
static uint32_t BlendAdd(uint32_t c, uint32_t p) {
    uint32_t a = ((c ^ p) & 0xfefefe) + (c & p) * 2;
    a = (a >> 8) & 0x10101;
    a = (a + 0x7f7f7f) ^ 0x7f7f7f;
    return (c - a + p) | a;
}

GAME_FN(0x4f6bc0, CDECLCALL, uint32_t, Surface_LightenRect24, (uint32_t unused, uint8_t *surface, uint32_t colour, int32_t *rect)) {
    int32_t buf[4];
    int32_t *r = (int32_t *)CALL(Canvas_ClipRect, surface, buf, rect);
    int32_t stride = (int32_t)FIELD(uint32_t, surface, 8);
    uint32_t base = FIELD(uint32_t, surface, 4);
    int32_t x0 = r[0];
    int32_t y0 = r[1];
    int32_t width = r[2] - x0;
    int32_t rem = (int32_t)((uint32_t)width & 7u);
    int32_t groups = width >> 3;
    if (y0 >= r[3]) return 0;
    uint32_t rowptr = base + (uint32_t)y0 * (uint32_t)stride + (uint32_t)x0 * 3u;
    int32_t rows = r[3] - y0;
    uint32_t c = colour & 0xffffffu;

    do {
        uint32_t p = rowptr;
        if (groups > 0) {
            int32_t g = groups;
            do {
                int k;
                for (k = 0; k < 5; k++) {
                    uint8_t *pp = (uint8_t *)(p + (uint32_t)k * 3u);
                    uint32_t pix = (uint32_t)pp[0] | ((uint32_t)pp[1] << 8) | ((uint32_t)pp[2] << 16);
                    uint32_t v = BlendAdd(c, pix);
                    CALL(Pixel24_Store, pp, v);
                }
                for (k = 5; k < 8; k++) {
                    uint8_t *pp = (uint8_t *)(p + (uint32_t)k * 3u);
                    uint32_t pix = (uint32_t)pp[0] | ((uint32_t)pp[1] << 8) | ((uint32_t)pp[2] << 16);
                    uint32_t v = BlendAdd(c, pix);
                    pp[0] = (uint8_t)v;
                    pp[1] = (uint8_t)(v >> 8);
                    pp[2] = (uint8_t)(v >> 16);
                }
                p += 24;
            } while (--g != 0);
        }
        if (rem > 0) {
            int32_t t = rem;
            do {
                uint8_t *pp = (uint8_t *)p;
                uint32_t pix = (uint32_t)pp[0] | ((uint32_t)pp[1] << 8) | ((uint32_t)pp[2] << 16);
                uint32_t v = BlendAdd(c, pix);
                pp[0] = (uint8_t)v;
                pp[1] = (uint8_t)(v >> 8);
                pp[2] = (uint8_t)(v >> 16);
                p += 3;
            } while (--t != 0);
        }
        rowptr += (uint32_t)stride;
    } while (--rows != 0);

    return 0;
}

/* adds a color to one pixel with saturation, byte by byte */
static uint32_t BlendPixel(uint32_t pixel, uint32_t color)
{
    uint32_t carry = ((pixel ^ color) & 0xfefefeu) + (pixel & color) * 2u;
    carry = (carry >> 8) & 0x10101u;
    carry = (carry + 0x7f7f7fu) ^ 0x7f7f7fu;
    return ((pixel - carry) + color) | carry;
}

/* blends a color into the clamped region of a surface's pixel buffer */
GAME_FN(0x4f6ed0, CDECLCALL, int32_t, Surface_LightenRect32, (uint32_t unused, uint8_t *surf, uint32_t color, int32_t *inRect))
{
    int32_t rect[4];
    uint32_t ret = CALL(Canvas_ClipRect, surf, rect, inRect);
    int32_t *clipped = (int32_t *)ret;

    int32_t left = clipped[0];
    int32_t top = clipped[1];
    int32_t right = clipped[2];
    int32_t bottom = clipped[3];

    uint32_t width = (uint32_t)right - (uint32_t)left;
    int32_t tail = (int32_t)(width & 7u);
    int32_t groups = ((int32_t)width < 0) ? -1 : ((int32_t)width >> 3);

    if (top >= bottom)
        return 0;

    uint32_t height = (uint32_t)bottom - (uint32_t)top;
    uint32_t base = FIELD(uint32_t, surf, 4);
    uint32_t stride = FIELD(uint32_t, surf, 8);

    uint32_t rowStart = base + (uint32_t)top * stride + (uint32_t)left * 4u;

    for (uint32_t y = 0; y < height; y++) {
        uint32_t at = rowStart;
        if (groups > 0) {
            for (int32_t g = 0; g < groups; g++) {
                uint32_t *px = (uint32_t *)at;
                px[0] = BlendPixel(px[0], color);
                px[1] = BlendPixel(px[1], color);
                px[2] = BlendPixel(px[2], color);
                px[3] = BlendPixel(px[3], color);
                px[4] = BlendPixel(px[4], color);
                px[5] = BlendPixel(px[5], color);
                px[6] = BlendPixel(px[6], color);
                px[7] = BlendPixel(px[7], color);
                at += 32u;
            }
        }
        if (tail > 0) {
            uint32_t *px = (uint32_t *)at;
            for (int32_t i = 0; i < tail; i++)
                px[i] = BlendPixel(px[i], color);
        }
        rowStart += stride;
    }
    return 0;
}

/* blends one 15-bit pixel halfway toward a color */
static uint16_t BlendPixel555(uint16_t px, uint32_t color) {
    uint32_t inverted = (uint16_t)~px;
    uint32_t masked = color & 0xffff;
    uint32_t t;

    t = ((inverted ^ masked) & 0x7bde) + (inverted & masked) * 2;
    t = (t >> 5) & 0x421;
    t = (t + 0x3def) ^ 0x3def;

    return (t | px) - (t | masked);
}

/* the same for two 15-bit pixels packed into one 32-bit word */
static uint32_t BlendPixelPair555(uint32_t px, uint32_t color) {
    uint32_t inverted = ~px;
    uint32_t t;

    t = ((inverted ^ color) & 0x7bde7bde) + (inverted & color) * 2;
    t = (t >> 5) & 0x4210421;
    t = (t + 0x3def3def) ^ 0x3def3def;

    return (t | px) - (t | color);
}

/* darkens a clamped rectangular region of a 15-bit surface, blending toward the given color */
GAME_FN(0x4f7140, CDECLCALL, uint32_t, Surface_DarkenRect555,
        (uint32_t unused1, uint8_t *surface, uint32_t unused3,
         uint32_t color16, uint32_t color32, int32_t *inRect))
{
    int32_t clipRect[4];
    int32_t *rect;
    uint8_t *pixels;
    uint32_t pitch;
    uint32_t left;
    int32_t top;
    int32_t bottom;
    uint32_t span;
    uint32_t tail;
    int32_t chunks;
    int32_t pairs;
    int32_t rowsLeft;
    uint8_t *row;

    rect = (int32_t *)CALL(Canvas_ClipRect, surface, clipRect, inRect);
    pixels = FIELD(uint8_t *, surface, 0x04);
    pitch = FIELD(uint32_t, surface, 0x08);

    left = rect[0];
    top = rect[1];
    bottom = rect[3];

    span = rect[2] - left;
    if (left & 1) {
        span -= 1;
    }

    tail = span & 7;
    chunks = (int32_t)span >> 3;
    pairs = tail >> 1;

    if (top >= bottom) {
        return 0;
    }

    row = pixels + top * pitch + left * 2;
    rowsLeft = bottom - top;

    do {
        uint8_t *dst = row;

        if (left & 1) {
            uint16_t *pixel = (uint16_t *)dst;
            *pixel = BlendPixel555(*pixel, color16);
            dst += 2;
        }

        uint32_t *quad = (uint32_t *)dst;
        for (int32_t i = chunks; i > 0; --i) {
            quad[0] = BlendPixelPair555(quad[0], color32);
            quad[1] = BlendPixelPair555(quad[1], color32);
            quad[2] = BlendPixelPair555(quad[2], color32);
            quad[3] = BlendPixelPair555(quad[3], color32);
            quad += 4;
        }

        for (int32_t i = pairs; i > 0; --i) {
            quad[0] = BlendPixelPair555(quad[0], color32);
            quad += 1;
        }

        if (tail & 1) {
            uint16_t *pixel = (uint16_t *)quad;
            *pixel = BlendPixel555(*pixel, color16);
        }

        row += pitch;
    } while (--rowsLeft != 0);

    return 0;
}

/* pixel - color, each byte clamped at 0 */
static uint32_t SubtractPixel(uint32_t pixel, uint32_t color) {
    uint32_t inverted = ~pixel;
    uint32_t shared = inverted & color;
    uint32_t mask = ((inverted ^ color) & 0xfefefe) + shared * 2;
    mask = (mask >> 8) & 0x10101;
    mask = (mask + 0x7f7f7f) ^ 0x7f7f7f;
    return (mask | pixel) - (mask | color);
}

static uint32_t Darkened(uint8_t *p, uint32_t color) {
    return SubtractPixel(*(uint32_t *)p & 0xffffff, color);
}

static void StorePixel(uint8_t *p, uint32_t value) {
    *(uint16_t *)p = value;
    p[2] = value >> 16;
}

/* subtracts a 24-bit color from a clipped rectangle of a 24-bit surface */
GAME_FN(0x4f73a0, CDECLCALL, uint32_t, Surface_DarkenRect24,
        (uint32_t unused, LockedPixels *surface, uint32_t color, int32_t *area)) {
    int32_t clipped[4];
    int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, surface, clipped, area);
    int32_t pitch = surface->pitch;
    uint8_t *pixels = surface->pixels;
    int32_t left = bounds[0];
    int32_t top = bounds[1];
    int32_t width = bounds[2] - left;
    int32_t bottom = bounds[3];
    int32_t blocks = width >> 3;
    int32_t rest = width & 7;
    color &= 0xffffff;

    if (top >= bottom)
        return 0;

    int32_t rows = bottom - top;
    uint8_t *row = (uint8_t *)((uint32_t)pixels + top * pitch + left * 3);

    while (rows != 0) {
        uint8_t *p = row;

        if (blocks > 0) {
            int32_t count = blocks;
            do {
                uint32_t value;
                value = Darkened(p, color);
                CALL(Pixel24_Store, p, value);
                value = Darkened(p + 3, color);
                CALL(Pixel24_Store, p + 3, value);
                value = Darkened(p + 6, color);
                CALL(Pixel24_Store, p + 6, value);
                value = Darkened(p + 9, color);
                CALL(Pixel24_Store, p + 9, value);
                value = Darkened(p + 12, color);
                CALL(Pixel24_Store, p + 12, value);
                value = Darkened(p + 15, color);
                CALL(Pixel24_Store, p + 15, value);
                StorePixel(p + 18, Darkened(p + 18, color));
                StorePixel(p + 21, Darkened(p + 21, color));
                p += 24;
                count--;
            } while (count != 0);
        }

        if (rest > 0) {
            int32_t count = rest;
            do {
                StorePixel(p, Darkened(p, color));
                p += 3;
                count--;
            } while (count != 0);
        }

        row += pitch;
        rows--;
    }

    return 0;
}

/* the part of the original's frame this uses */
typedef struct DarkenFrame {
    int32_t unused_00[4];
    int32_t rest;
    int32_t pitch;
    int32_t clip[4];
    int32_t unused_28[2];
    uint32_t rows;
    int32_t unused_34;
    uint32_t row;
} DarkenFrame;

/* takes color away from each channel of the pixel, stopping at zero */
static inline uint32_t Darken(uint32_t pixel, uint32_t color) {
    uint32_t inverted = ~pixel;
    uint32_t sum = ((inverted ^ color) & 0xfefefe) + (inverted & color) * 2;
    uint32_t carry = (sum >> 8) & 0x10101;
    uint32_t full = (carry + 0x7f7f7f) ^ 0x7f7f7f;
    return (pixel | full) - (color | full);
}

/* darkens a clipped rectangle of a 32-bit surface by subtracting one color from every pixel.
 * The blitter is handed the surface from its ready field on, so the pixels and pitch sit just past it */
GAME_FN(0x4f76b0, CDECLCALL, uint32_t, Surface_DarkenRect32,
        (uint32_t unused, uint8_t *ctx, uint32_t color, int32_t *in_rect))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    DarkenFrame *slots = (DarkenFrame *)frame;
    int32_t *clip = slots->clip;
    Surface *surface = (Surface *)(ctx - offsetof(Surface, ready));

    (void)unused;

    clip[0] = 0;
    clip[1] = 0;
    clip[2] = 0;
    clip[3] = 0;

    int32_t *clipped = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, ctx, clip, in_rect);
    int32_t left = clipped[0];
    int32_t pitch = surface->pitch;
    uint32_t pixels = (uint32_t)(uintptr_t)surface->pixels;
    slots->pitch = pitch;

    int32_t top = clipped[1];
    int32_t right = clipped[2];
    int32_t bottom = clipped[3];
    uint32_t width = (uint32_t)right - (uint32_t)left;
    uint32_t tail = width & 7u;
    uint32_t blocks_bits = width >> 3;
    if (width & 0x80000000u)
        blocks_bits |= 0xE0000000u;
    int32_t block_count = (int32_t)blocks_bits;
    slots->rest = tail;

    if (top >= bottom)
        return 0;

    uint32_t rows = (uint32_t)bottom - (uint32_t)top;
    slots->rows = rows;

    uint32_t row_addr = pixels + (uint32_t)top * (uint32_t)pitch + (uint32_t)left * 4u;
    slots->row = row_addr;

    do {
        uint32_t addr = row_addr;

        for (int32_t block = 0; block < block_count; ++block) {
            for (int i = 0; i < 8; ++i) {
                uint32_t *pixel = (uint32_t *)(uintptr_t)(addr + (uint32_t)i * 4u);
                *pixel = Darken(*pixel, color);
            }
            addr += 0x20u;
        }

        int32_t tail_now = slots->rest;
        for (int32_t i = 0; i < tail_now; ++i) {
            uint32_t *pixel = (uint32_t *)(uintptr_t)addr;
            *pixel = Darken(*pixel, color);
            addr += 4u;
        }

        row_addr = slots->row + slots->pitch;
        rows = slots->rows - 1;
        slots->row = row_addr;
        slots->rows = rows;
    } while (rows != 0);

    return 0;
}
