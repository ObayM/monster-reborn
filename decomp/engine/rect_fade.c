/* Fading a rectangle */
#include "../pixels.h"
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

/* Looks the channels of a clipped rectangle of 24-bit pixels up in one row of Pixel_MulTable.
 * The blitter is handed the surface from its ready field on, so the pixels and pitch sit just past it */
GAME_FN(0x51c390, CDECLCALL, uint32_t, Surface_FadeRectRgb24,
        (uint32_t unused, uint8_t *blit, int32_t level, int32_t *rect)) {
    Surface *surface = (Surface *)(blit - offsetof(Surface, ready));
    int32_t clipped[4];
    uint32_t result;
    int32_t *bounds;
    int32_t left, top, width, bottom, blocks, rest;
    uint32_t stride, data, row, rows, table;

    (void)unused;

    result = CALL(Canvas_ClipRect, blit, clipped, rect);
    bounds = (int32_t *)result;

    left = bounds[0];
    top = bounds[1];
    width = (int32_t)((uint32_t)bounds[2] - (uint32_t)bounds[0]);
    bottom = bounds[3];

    stride = surface->pitch;
    data = (uint32_t)surface->pixels;

    blocks = (int32_t)(((uint32_t)width >> 3) | ((width < 0) ? 0xE0000000u : 0u));
    rest = (int32_t)((uint32_t)width & 7u);

    if (top >= bottom)
        return 0;

    row = data + (uint32_t)top * stride + (uint32_t)left * 3u;
    rows = (uint32_t)bottom - (uint32_t)top;
    table = ADDR(Pixel_MulTable) + ((uint32_t)level << 8);

    do {
        uint32_t start = row;

        if (blocks > 0) {
            uint32_t group = row;
            int32_t count = blocks;

            do {
                for (int i = 0; i < 8; i++) {
                    uint32_t pixel = group + i * 3;
                    uint8_t first = *(uint8_t *)pixel;
                    uint8_t second = *(uint8_t *)(pixel + 1);
                    uint8_t third = *(uint8_t *)(pixel + 2);
                    uint32_t new_first = *(uint8_t *)(table + first);
                    uint32_t new_second = *(uint8_t *)(table + second);
                    uint32_t new_third = *(uint8_t *)(table + third);
                    /* the helper takes new_second instead of third only on the first pixel of a group */
                    uint32_t arg = (i == 0) ? new_second : (uint32_t)third;

                    CALL_FAST(AT_Pixel24_SetReversed, (uint8_t *)pixel, arg, new_third, new_second, new_first);
                }
                group += 8 * 3;
                count--;
            } while (count != 0);

            start = group;
        }

        if (rest > 0) {
            uint32_t pixel = start;
            int32_t count = rest;

            do {
                uint8_t first = *(uint8_t *)pixel;
                uint8_t second = *(uint8_t *)(pixel + 1);
                uint8_t third = *(uint8_t *)(pixel + 2);
                uint8_t new_first = *(uint8_t *)(table + first);
                uint8_t new_second = *(uint8_t *)(table + second);
                uint8_t new_third = *(uint8_t *)(table + third);

                *(uint8_t *)(pixel + 1) = new_second;
                *(uint8_t *)(pixel + 2) = new_third;
                *(uint8_t *)pixel = new_first;

                pixel += 3;
                count--;
            } while (count != 0);
        }

        row += stride;
        rows--;
    } while (rows != 0);

    return 0;
}

/* sends one pixel's three bytes through the fade table */
static void RemapPixel3(uint8_t *pixel, uint8_t *table)
{
    uint32_t out0 = table[pixel[0]];
    uint32_t out1 = table[pixel[1]];
    uint32_t out2 = table[pixel[2]];
    CALL(Pixel24_Set, pixel, out0, out1, out2);
}

/* Remaps the pixels of the clamped rectangle through a 256-byte table selected by pal_id */
GAME_FN(0x51c600, CDECLCALL, uint32_t, Surface_FadeRectBgr24,
        (uint32_t unused, uint8_t *img, int32_t pal_id, int32_t *rect_in)) {
    int32_t clipped[4];
    int32_t *rect;
    uint32_t base;
    int32_t pitch;
    int32_t left, top, right, bottom;
    int32_t width;
    int32_t groups;
    uint32_t rest;
    uint8_t *table;
    uint32_t rows;
    uint8_t *row;

    (void)unused;
    rect = (int32_t *)CALL(Canvas_ClipRect, img, clipped, rect_in);
    base = FIELD(uint32_t, img, 4);
    pitch = FIELD(int32_t, img, 8);
    left = rect[0];
    top = rect[1];
    right = rect[2];
    bottom = rect[3];
    width = (int32_t)((uint32_t)right - (uint32_t)left);
    groups = (int32_t)(((uint32_t)width >> 3) | ((width < 0) ? 0xE0000000u : 0u));
    rest = (uint32_t)width & 7u;
    if (top >= bottom) {
        return 0;
    }
    table = (uint8_t *)(ADDR(Pixel_MulTable) + ((uint32_t)pal_id << 8));
    rows = (uint32_t)bottom - (uint32_t)top;
    row = (uint8_t *)(base + (uint32_t)top * (uint32_t)pitch + (uint32_t)left * 3u);

    for (;;) {
        uint8_t *pixel = row;
        if (groups > 0) {
            int32_t count = groups;
            uint8_t *q = pixel;
            do {
                RemapPixel3(q, table);
                RemapPixel3(q + 3, table);
                RemapPixel3(q + 6, table);
                RemapPixel3(q + 9, table);
                RemapPixel3(q + 12, table);
                RemapPixel3(q + 15, table);
                RemapPixel3(q + 18, table);
                RemapPixel3(q + 21, table);
                q += 24;
            } while (--count != 0);
            pixel = q;
        }
        if (rest != 0) {
            uint32_t i = rest;
            uint8_t *q = pixel;
            do {
                uint32_t b0 = q[0];
                uint32_t b1 = q[1];
                uint32_t b2 = q[2];
                uint32_t t0 = table[b0];
                uint32_t t1 = table[b1];
                uint32_t t2 = table[b2];
                q[1] = (uint8_t)t1;
                q[0] = (uint8_t)t0;
                q[2] = (uint8_t)t2;
                q += 3;
            } while (--i != 0);
        }
        row = (uint8_t *)((uint32_t)row + (uint32_t)pitch);
        if (--rows == 0) {
            break;
        }
    }
    return 0;
}

typedef struct Rect4 {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
} Rect4;
_Static_assert(offsetof(Rect4, left) == 0 && offsetof(Rect4, top) == 4 &&
               offsetof(Rect4, right) == 8 && offsetof(Rect4, bottom) == 0xc, "Rect4");

typedef struct Surf51 {
    uint32_t f0;     /* 0x00 */
    uint8_t *pixels; /* 0x04 */
    int32_t stride;  /* 0x08 */
} Surf51;
_Static_assert(offsetof(Surf51, pixels) == 4 && offsetof(Surf51, stride) == 8, "Surf51");

/* recolors a clamped rectangle of a 32bpp surface through a 256-entry palette table, zeroing alpha */
GAME_FN(0x51c870, CDECLCALL, int32_t, Surface_FadeRectRgb32,
        (uint32_t unused, Surf51 *surf, uint32_t palette, uint32_t inRect))
{
    Rect4 out;
    Rect4 *rect = (Rect4 *)CALL(Canvas_ClipRect, surf, &out, (int32_t *)inRect);

    int32_t left = rect->left;
    int32_t top = rect->top;
    int32_t right = rect->right;
    int32_t bottom = rect->bottom;
    uint8_t *pixels = surf->pixels;
    int32_t stride = surf->stride;

    int32_t width = (int32_t)((uint32_t)right - (uint32_t)left);
    int32_t blocks = width >> 3;
    uint32_t rest = (uint32_t)width & 7;

    if (top >= bottom) {
        return 0;
    }

    int32_t rows = (int32_t)((uint32_t)bottom - (uint32_t)top);
    uint8_t *row = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)pixels
                                          + (uint32_t)top * (uint32_t)stride
                                          + (uint32_t)left * 4u);
    const uint8_t *table = (const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + ((uint32_t)palette << 8));

    do {
        uint8_t *pixel = row;

        if (blocks > 0) {
            int32_t i = blocks;
            do {
                uint8_t *q = pixel;
                int k = 8;
                do {
                    q[2] = table[q[2]];
                    q[1] = table[q[1]];
                    q[0] = table[q[0]];
                    q[3] = 0;
                    q += 4;
                } while (--k != 0);
                pixel += 32;
            } while (--i != 0);
        }

        if (rest != 0) {
            uint8_t *q = pixel;
            uint32_t k = rest;
            do {
                q[2] = table[q[2]];
                q[1] = table[q[1]];
                q[0] = table[q[0]];
                q[3] = 0;
                q += 4;
            } while (--k != 0);
        }

        row += stride;
    } while (--rows != 0);

    return 0;
}

/* Remaps the three low bytes of every 32-bit pixel inside a clamped rect through a 256-byte
   palette table at Pixel_MulTable + index*256, and zeroes the high byte of each pixel. */
typedef struct PixelBuf PixelBuf;

struct PixelBuf {
    uint32_t unknown; /* 0x00 */
    uint8_t *pixels;  /* 0x04 */
    int32_t stride;   /* 0x08 */
};
_Static_assert(offsetof(PixelBuf, pixels) == 4 && offsetof(PixelBuf, stride) == 8, "PixelBuf");

static uint8_t MulTable_Lookup(uint32_t tableOffset, uint8_t value)
{
    return *(const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + tableOffset + (uint32_t)value);
}

static void MulTable_Pixel(uint8_t *pixel, uint32_t tableOffset)
{
    uint8_t remapped;
    remapped = MulTable_Lookup(tableOffset, pixel[0]);
    pixel[0] = remapped;
    remapped = MulTable_Lookup(tableOffset, pixel[1]);
    pixel[1] = remapped;
    remapped = MulTable_Lookup(tableOffset, pixel[2]);
    pixel[3] = 0;
    pixel[2] = remapped;
}

GAME_FN(0x51cae0, CDECLCALL, uint32_t, Surface_FadeRectBgr32,
        (uint32_t unused, PixelBuf *surf, int32_t palette, int32_t *inRect))
{
    int32_t clampedRect[4];
    uint32_t clipped = CALL(Canvas_ClipRect, (uint8_t *)surf, (int32_t *)clampedRect, inRect);
    int32_t *rect = (int32_t *)(uintptr_t)clipped;
    int32_t left = rect[0];
    int32_t stride = surf->stride;
    uint8_t *pixels = surf->pixels;
    int32_t top = rect[1];
    int32_t width = rect[2] - left;
    int32_t bottom = rect[3];
    int32_t blocks = width >> 3;
    int32_t leftover = width & 7;
    uint32_t tableOffset;
    int32_t rows;
    uint8_t *row;

    if (top >= bottom)
        return 0;

    tableOffset = (uint32_t)palette << 8;
    rows = bottom - top;
    row = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)pixels
                                 + (uint32_t)top * (uint32_t)stride
                                 + (uint32_t)left * 4u);
    do {
        uint8_t *pixel = row;
        int32_t block, i;
        for (block = blocks; block > 0; --block) {
            for (i = 0; i < 8; ++i) {
                MulTable_Pixel(pixel + i * 4, tableOffset);
            }
            pixel += 32;
        }
        for (i = leftover; i > 0; --i) {
            MulTable_Pixel(pixel, tableOffset);
            pixel += 4;
        }
        row = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)row + (uint32_t)stride);
        --rows;
    } while (rows != 0);
    return 0;
}

/* Turns one packed 565 pixel into its faded 32-bit form through the multiply table. */
static void ConvertPixel565(uint32_t addr, uint32_t base)
{
    uint16_t color = *(uint16_t *)addr;
    uint8_t *tbl = (uint8_t *)ADDR(Pixel_MulTable);
    uint32_t blue  = tbl[base + (((uint32_t)color << 3) & 0xff)];
    uint32_t green = tbl[base + (((uint32_t)color >> 3) & 0xfc)];
    uint32_t red   = tbl[base + (((uint32_t)color >> 8) & 0xf8)];
    CALL(Pixel565_Set, (void *)addr, red, green, blue);
}

/* Fades a clipped rectangle on a 565 surface by scaling each pixel's colors through the table. */
GAME_FN(0x51cd50, CDECLCALL, uint32_t, Surface_FadeRectAlpha565,
        (uint32_t unused, uint8_t *self, uint32_t palette, int32_t *rect))
{
    uint32_t out[4];
    uint32_t *clipped = (uint32_t *)CALL(Canvas_ClipRect, self, out, rect);
    uint32_t left = clipped[0];
    int32_t stride = *(int32_t *)(self + 8);
    uint32_t pixels = *(uint32_t *)(self + 4);
    int32_t top = (int32_t)clipped[1];
    int32_t right = (int32_t)clipped[2];
    int32_t bottom = (int32_t)clipped[3];
    int32_t width = (int32_t)((uint32_t)right - left);
    int32_t rem = (int32_t)((uint32_t)width & 7);
    /* signed width / 8, kept in the form the original division compiled to */
    int32_t groups = (int32_t)(((uint32_t)width >> 3) | ((width < 0) ? 0xe0000000 : 0));

    if (top >= bottom) return 0;

    uint32_t row = pixels + (uint32_t)top * (uint32_t)stride + left * 4;
    int32_t rows = (int32_t)((uint32_t)bottom - (uint32_t)top);
    uint32_t base = (palette & 0xff) << 8;

    do {
        uint32_t p = row;
        if (groups > 0) {
            int32_t n = groups;
            do {
                ConvertPixel565(p, base);
                ConvertPixel565(p + 4, base);
                ConvertPixel565(p + 8, base);
                ConvertPixel565(p + 12, base);
                ConvertPixel565(p + 16, base);
                ConvertPixel565(p + 20, base);
                ConvertPixel565(p + 24, base);
                ConvertPixel565(p + 28, base);
                p += 32;
            } while (--n);
        }
        if (rem > 0) {
            int32_t n = rem;
            do {
                ConvertPixel565(p, base);
                p += 4;
            } while (--n);
        }
        row += (uint32_t)stride;
    } while (--rows);

    return 0;
}

/* Writes one 555 pixel back with each of its three channels scaled through the shade row of the palette table. */
static void PlotShadedPixel(uint32_t dst, uint32_t shade_row, uint32_t pixel)
{
    uint8_t blue = TAB8(MUL_TABLE, shade_row + ((pixel & 0x1f) << 3));
    uint8_t green = TAB8(MUL_TABLE, shade_row + ((pixel >> 2) & 0xf8));
    uint8_t red = TAB8(MUL_TABLE, shade_row + ((pixel >> 7) & 0xf8));
    CALL(Pixel555_Set, (uint16_t *)dst, red, green, blue);
}

/* Fades a clipped rectangle of a 555 surface by scaling every pixel through the shade row of the palette table. */
GAME_FN(0x51d0d0, CDECLCALL, uint32_t, Surface_FadeRectAlpha555,
        (uint32_t unused, struct surface *surf, uint32_t shade, int32_t *in_rect))
{
    int32_t rect[4];
    int32_t *clip;
    uint32_t left, top, right, bottom;
    int32_t pitch;
    uint32_t base, width, extra, rows, row_addr, shade_row;
    int32_t blocks;

    (void)unused;

    clip = (int32_t *)CALL(Canvas_ClipRect, surf, rect, in_rect);
    left = clip[0];
    top = clip[1];
    right = clip[2];
    bottom = clip[3];
    pitch = surf->pitch;
    base = surf->base;
    width = right - left;
    extra = width & 7;
    blocks = (int32_t)width >> 3;

    if ((int32_t)top >= (int32_t)bottom)
        return 0;

    rows = bottom - top;
    row_addr = base + top * (uint32_t)pitch + (left << 2);
    shade_row = (shade << 8) & 0xffff;

    do {
        uint32_t dst = row_addr;
        int32_t count = blocks;

        if (count > 0) {
            do {
                uint32_t i;
                for (i = 0; i < 8; i++) {
                    uint32_t pixel = *(const uint16_t *)(uintptr_t)dst;
                    PlotShadedPixel(dst, shade_row, pixel);
                    dst += 4;
                }
                count--;
            } while (count != 0);
        }

        if (extra != 0) {
            uint32_t tail = extra;
            do {
                uint32_t pixel = *(const uint16_t *)(uintptr_t)dst;
                PlotShadedPixel(dst, shade_row, pixel);
                dst += 4;
                tail--;
            } while (tail != 0);
        }

        row_addr += (uint32_t)pitch;
        rows--;
    } while (rows != 0);

    return 0;
}

/* just what the fading loop needs about a surface: its pixels and their row stride */
typedef struct PixelBuffer {
    uint32_t field_00;  /* 0x00 */
    uint8_t *pixels;    /* 0x04 */
    int32_t stride;     /* 0x08 */
} PixelBuffer;
_Static_assert(offsetof(PixelBuffer, pixels) == 4 &&
               offsetof(PixelBuffer, stride) == 8, "PixelBuffer");

/* Maps the blue, green and red bytes of one pixel through the table and makes it opaque. */
static void FadePixelRgba32(uint32_t pixel_addr, const uint8_t *table)
{
    uint8_t *pixel = (uint8_t *)(uintptr_t)pixel_addr;
    uint8_t faded;

    faded = table[pixel[2]];
    pixel[2] = faded;
    faded = table[pixel[1]];
    pixel[1] = faded;
    faded = table[pixel[0]];
    pixel[3] = 0xff;
    pixel[0] = faded;
}

/* clamps a rectangle, applies a 256-entry palette table to RGB bytes, and forces alpha to 0xff */
GAME_FN(0x51d440, CDECLCALL, uint32_t, Surface_FadeRectRgba32,
        (uint32_t unused_param, PixelBuffer *surface, uint32_t table_set, int32_t *clip_in))
{
    int32_t rect[4];
    uint32_t result = CALL(Canvas_ClipRect, surface, rect, clip_in);
    int32_t *bounds = (int32_t *)(uintptr_t)result;

    int32_t left = bounds[0];
    int32_t top = bounds[1];
    int32_t right = bounds[2];
    int32_t bottom = bounds[3];
    int32_t width = (int32_t)((uint32_t)right - (uint32_t)left);
    int32_t groups = width >> 3;
    uint32_t leftover = (uint32_t)width & 7u;

    uint8_t *pixels = surface->pixels;
    int32_t stride = surface->stride;

    if (top < bottom) {
        uint32_t rows = (uint32_t)bottom - (uint32_t)top;
        uint32_t row_addr = (uint32_t)(uintptr_t)pixels
                          + (uint32_t)top * (uint32_t)stride
                          + (uint32_t)left * 4u;
        const uint8_t *table =
            (const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + (table_set << 8));

        do {
            uint32_t pixel_addr = row_addr;

            if (groups > 0) {
                uint32_t remaining_groups = (uint32_t)groups;
                do {
                    uint32_t i;
                    for (i = 0; i < 8u; i++) {
                        FadePixelRgba32(pixel_addr + i * 4u, table);
                    }
                    pixel_addr += 0x20u;
                } while (--remaining_groups != 0);
            }

            if (leftover != 0) {
                uint32_t remaining_pixels = leftover;
                do {
                    FadePixelRgba32(pixel_addr, table);
                    pixel_addr += 4u;
                } while (--remaining_pixels != 0);
            }

            row_addr += (uint32_t)stride;
        } while (--rows != 0);
    }

    (void)unused_param;
    return 0;
}

/* Remaps the RGB bytes of a surface rectangle through a palette row and forces alpha to 0xff. */
typedef struct SurfaceView SurfaceView;

struct SurfaceView {
    uint32_t unknown0; /* 0x00 */
    uint8_t *data;     /* 0x04 */
    int32_t stride;    /* 0x08 */
};
_Static_assert(offsetof(SurfaceView, data) == 4 && offsetof(SurfaceView, stride) == 8, "SurfaceView");

static void RemapOnePixel(uint8_t *pixel, const uint8_t *pal) {
    pixel[0] = pal[pixel[0]];
    pixel[1] = pal[pixel[1]];
    uint8_t blue = pal[pixel[2]];
    pixel[3] = 0xff;
    pixel[2] = blue;
}

GAME_FN(0x51d6b0, CDECLCALL, uint32_t, Surface_FadeRectBgra32,
        (uint32_t unused, SurfaceView *surface, uint32_t paletteIndex, int32_t *inRect)) {
    int32_t clip[4];
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, surface, clip, inRect);

    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];
    int32_t width = (int32_t)((uint32_t)right - (uint32_t)left);
    int32_t full = width >> 3;
    int32_t rem = (int32_t)((uint32_t)width & 7u);

    if (top >= bottom) {
        return 0;
    }

    int32_t stride = surface->stride;
    uint32_t rows = (uint32_t)bottom - (uint32_t)top;
    uint32_t row_addr = (uint32_t)(uintptr_t)surface->data
                      + (uint32_t)top * (uint32_t)stride
                      + (uint32_t)left * 4u;
    const uint8_t *pal = (const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + (paletteIndex << 8));

    for (uint32_t row = rows; row != 0; row--) {
        uint8_t *pixel = (uint8_t *)(uintptr_t)row_addr;
        if (full > 0) {
            for (int32_t n = full; n != 0; n--) {
                RemapOnePixel(pixel + 0, pal);
                RemapOnePixel(pixel + 4, pal);
                RemapOnePixel(pixel + 8, pal);
                RemapOnePixel(pixel + 12, pal);
                RemapOnePixel(pixel + 16, pal);
                RemapOnePixel(pixel + 20, pal);
                RemapOnePixel(pixel + 24, pal);
                RemapOnePixel(pixel + 28, pal);
                pixel += 32;
            }
        }
        if (rem > 0) {
            for (int32_t n = rem; n != 0; n--) {
                RemapOnePixel(pixel, pal);
                pixel += 4;
            }
        }
        row_addr += (uint32_t)stride;
    }
    return 0;
}
