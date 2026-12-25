/* Canvas filters and recoloring */
#include "../types/canvas.h"
#include "../pixels.h"

GAME_EMPTY_INIT(0x495280, Canvas_StaticInit1)

/* returns the 32-bit field at offset 0x10 of this object */
GAME_FN(0x4952b0, THISCALL, uint32_t, DistortMap_GetData, (uint32_t self)) {
    return *(uint32_t *)(self + 0x10);
}

/* always 0 */
GAME_FN(0x4952c0, THISCALL, uint32_t, Canvas_ReturnZero, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f))
{
    return 0;
}

static uint32_t read_u32(uint32_t addr) {
    return *(uint32_t *)(uintptr_t)addr;
}

static void write_u32(uint32_t addr, uint32_t val) {
    *(uint32_t *)(uintptr_t)addr = val;
}

/* Draws the source through a map of per pixel offsets. */
GAME_FN(0x4952d0, THISCALL, uint32_t, Canvas_DrawDistorted,
        (uint32_t self, uint32_t source, uint32_t map,
         uint32_t dst_x, uint32_t dst_y,
         uint32_t point, uint32_t clip_rect))
{
    uint32_t point_x, point_y;

    if (point == 0) {
        point_x = 0;
        point_y = 0;
    } else {
        point_x = read_u32(point);
        point_y = read_u32(point + 4);
    }

    if (CALL(Canvas_ClipBlit, self, source, dst_x, dst_y, point, 0, clip_rect) != 0)
        return 0;

    uint32_t dst_bottom = read_u32(self + 0x84);
    uint32_t dst_right = read_u32(self + 0x80);
    uint32_t dst_rows = read_u32(self + 0x20);
    uint32_t source_canvas = read_u32(source + 8);
    uint32_t src_rows = read_u32(source_canvas + 0x20);
    uint32_t dst_left = read_u32(self + 0x78);
    uint32_t src_left = read_u32(self + 0x68);
    uint32_t dst_top = read_u32(self + 0x7c);
    uint32_t src_top = read_u32(self + 0x6c);

    uint32_t map_data = CALL(DistortMap_GetData, map);

    uint32_t column_base = point_x - src_left;
    uint32_t row_base = point_y - src_top;

    uint32_t y = dst_top;
    if ((int32_t)y < (int32_t)dst_bottom) {
        uint32_t column_step = column_base << 3;
        uint32_t map_row = map_data + (row_base << 2);
        uint32_t dst_row_slot = dst_rows + (dst_top << 2);
        uint32_t rows_to_source = src_top - dst_top;
        uint32_t columns_to_source = src_left - dst_left;

        do {
            uint32_t dst_row = read_u32(dst_row_slot);
            uint32_t entry_ptr = read_u32(map_row) + column_step;

            uint32_t x = dst_left;
            if ((int32_t)x < (int32_t)dst_right) {
                do {
                    uint32_t offset_y = read_u32(entry_ptr + 4);
                    uint32_t src_y = offset_y + rows_to_source + y;
                    uint32_t offset_x = read_u32(entry_ptr);
                    uint32_t src_x = offset_x + columns_to_source + x;
                    uint32_t src_row = read_u32(src_rows + (src_y << 2));
                    uint32_t pixel = read_u32(src_row + (src_x << 2));

                    write_u32(dst_row + (x << 2), pixel);

                    entry_ptr += 8;
                    x++;
                } while ((int32_t)x < (int32_t)dst_right);
            }

            y++;
            dst_row_slot += 4;
            map_row += 4;
        } while ((int32_t)y < (int32_t)dst_bottom);
    }

    return 0;
}

GAME_EMPTY_INIT(0x495440, Canvas_StaticInit2)
GAME_EMPTY_INIT(0x495470, Canvas_StaticInit3)
GAME_EMPTY_INIT(0x4954a0, Canvas_StaticInit4)

/* Uses alpha if the source has it, else the key color. */
GAME_FN(0x498010, THISCALL, uint32_t, Canvas_DrawAuto,
        (Canvas *self, CanvasRef *source, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    /* the source's own has-alpha check, its vtable's SURFACE slot is not in the headers */
    uint32_t has_alpha = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, source, 0), 0x40), source);

    if ((has_alpha & 0xff) == 0) {
        return VCALL(self, CANVAS_DRAW_KEYED, source, arg2, arg3, arg4, arg5, arg6);
    }
    return VCALL(self, CANVAS_DRAW_ALPHA, source, arg2, arg3, arg4, arg5, arg6);
}

/* spreads mode into a three-byte shade, asks obj for its opacity and fades obj onto self with it */
GAME_FN(0x498060, FASTCALL, uint32_t, Canvas_DrawFaded, (uint32_t self, uint32_t edx_in, uint32_t obj, uint32_t arg2, uint32_t arg3, uint32_t mode, uint32_t arg5, uint32_t arg6, uint32_t arg7)) {
    if (mode == 0)
        return 0;

    if (mode == 0x100)
        return VCALL(self, CANVAS_DRAW_AUTO, obj, arg2, arg3, arg5, arg6, arg7);

    uint32_t shade = ((mode << 8) | mode) << 8 | mode;
    uint32_t complement = 0x00ffffffu - shade;

    uint32_t opacity = CALL_FAST(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x40), obj, edx_in);

    if ((opacity & 0xff) == 0)
        return VCALL(self, CANVAS_DRAW_MIX_KEYED, obj, arg2, arg3, complement, shade, arg5, arg6, arg7);

    return VCALL(self, CANVAS_DRAW_ALPHA_MIX, obj, arg2, arg3, complement, shade, arg5, arg6, arg7);
}

typedef struct ImageFilter ImageFilter;

struct ImageFilter {
    uint32_t unknown0;   /* 0x00 */
    uint32_t unknown1;   /* 0x04 */
    uint32_t *pixels;    /* 0x08 */
    int32_t left;        /* 0x0c */
    int32_t top;         /* 0x10 */
    int32_t right;       /* 0x14 */
    int32_t bottom;      /* 0x18 */
};
_Static_assert(
    offsetof(ImageFilter, pixels) == 0x08 &&
    offsetof(ImageFilter, left) == 0x0c &&
    offsetof(ImageFilter, top) == 0x10 &&
    offsetof(ImageFilter, right) == 0x14 &&
    offsetof(ImageFilter, bottom) == 0x18,
    "ImageFilter");

/* Applies the packed-pixel neighborhood filter to the clipped rectangle of an image. */
GAME_FN(0x498110, THISCALL, uint32_t, Canvas_BlurRect, (ImageFilter *self, int32_t *rect)) {
    int32_t min_x, min_y, max_x, max_y;

    if (rect == NULL) {
        min_x = self->left;
        min_y = self->top;
        max_x = self->right;
        max_y = self->bottom;
    } else {
        min_x = rect[0];
        min_y = rect[1];
        max_x = rect[2];
        max_y = rect[3];
    }

    if (min_x < self->left) {
        min_x = self->left;
    }
    if (min_y < self->top) {
        min_y = self->top;
    }
    if (max_x > self->right) {
        max_x = self->right;
    }
    if (max_y > self->bottom) {
        max_y = self->bottom;
    }

    if (min_x >= max_x || min_y >= max_y) {
        return 1;
    }

    int32_t width = (int32_t)((uint32_t)max_x - (uint32_t)min_x);
    if (width <= 3) {
        return 2;
    }

    int32_t height = (int32_t)((uint32_t)max_y - (uint32_t)min_y);
    if (height <= 3) {
        return 2;
    }

    uint32_t *saved = (uint32_t *)CALL(Mem_Alloc, (uint32_t)width * 4u);
    uint32_t stride = (uint32_t)self->right;
    uint8_t *base = (uint8_t *)self->pixels;

    int32_t y = min_y;
    int32_t limit = (int32_t)((uint32_t)max_y - 1u);

    while (y < limit) {
        uint32_t cur_idx = (uint32_t)y * stride + (uint32_t)min_x;
        uint32_t prev_idx = ((uint32_t)y - 1u) * stride + (uint32_t)min_x;
        uint32_t next_idx = ((uint32_t)y + 1u) * stride + (uint32_t)min_x;

        uint32_t *cur = (uint32_t *)(base + cur_idx * 4u);
        uint32_t *prev = (uint32_t *)(base + prev_idx * 4u);
        uint32_t *next = (uint32_t *)(base + next_idx * 4u);

        if (y == min_y) {
            for (int32_t x = 0; x < width; x++) {
                saved[x] = cur[x];
            }
        } else {
            uint32_t center, right, below, above, value, old;

            center = cur[0] & 0x3ff8f8f8;
            right = cur[1] & 0x7ff8f8f8;
            value = right + center * 2;

            below = next[0] & 0xfff8f8f8;
            value = below + value * 2;

            above = prev[0] & 0xfff8f8f8;
            value += above;
            value >>= 3;

            old = saved[0];
            prev[0] = old;
            saved[0] = value;

            for (int32_t x = 1; x < width - 1; x++) {
                center = cur[x] & 0x3ff8f8f8;
                right = cur[x + 1] & 0xfff8f8f8;
                uint32_t left = cur[x - 1] & 0xfff8f8f8;
                below = next[x] & 0xfff8f8f8;
                above = prev[x] & 0xfff8f8f8;

                value = right + center * 4;
                value += left;
                value += below;
                value += above;
                value >>= 3;

                old = saved[x];
                prev[x] = old;
                saved[x] = value;
            }

            int32_t x = width - 1;
            center = cur[x] & 0x3ff8f8f8;
            uint32_t left = cur[x - 1] & 0x7ff8f8f8;
            value = left + center * 2;

            below = next[x] & 0xfff8f8f8;
            value = below + value * 2;

            above = prev[x] & 0xfff8f8f8;
            value += above;
            value >>= 3;

            old = saved[x];
            prev[x] = old;
            saved[x] = value;
        }

        y = (int32_t)((uint32_t)y + 1u);
    }

    int32_t last_y = (int32_t)((uint32_t)y - 1u);
    uint32_t final_idx = (uint32_t)last_y * stride + (uint32_t)min_x;
    uint8_t *dest1 = base + final_idx * 4u;

    for (int32_t x = 0; x < width; x++) {
        ((uint32_t *)dest1)[x] = saved[x];
    }

    uint8_t *dest2 = dest1 + stride * 4u;
    for (int32_t x = 0; x < width; x++) {
        ((uint32_t *)dest2)[x] = saved[x];
    }

    if (saved != NULL) {
        CALL(Mem_Free, (uint32_t)saved);
    }

    return 0;
}

/* fills a clipped rectangle in step-sized blocks, replicating each block's first pixel */
GAME_FN(0x4983f0, THISCALL, uint32_t, Canvas_Mosaic, (uint32_t self, uint32_t step, uint32_t inRect))
{
    if (step == 0)
        return 0xfffffffeu;

    int32_t clipped[4];
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, self, clipped, inRect);
    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];

    uint32_t bounds = CALL(Canvas_GetBounds, self);
    uint32_t pitch = FIELD(uint32_t, bounds, 8);
    uint32_t pixels = CALL(Canvas_GetPixels, self);

    if (top >= bottom)
        return 0;

    uint32_t rows_left = (uint32_t)bottom - (uint32_t)top;
    uint32_t row = pixels + (((uint32_t)top * pitch + (uint32_t)left) << 2);
    uint32_t row_step = (pitch * step) << 2;

    do {
        int32_t next_top = (int32_t)((uint32_t)top + step);
        int32_t block_height = next_top <= bottom ? (int32_t)step : (int32_t)rows_left;

        if (left < right) {
            uint32_t block = row;
            int32_t x = left;
            int32_t width = (int32_t)step;
            uint32_t rest = (uint32_t)right - (uint32_t)left;

            do {
                x = (int32_t)((uint32_t)x + (uint32_t)width);
                if (x > right)
                    width = (int32_t)rest;

                uint32_t value = *(volatile uint32_t *)(uintptr_t)block;
                uint32_t line = block;

                for (int32_t n = block_height; n > 0; n--) {
                    for (int32_t i = 0; i < width; i++)
                        *(volatile uint32_t *)(uintptr_t)(line + (uint32_t)i * 4) = value;
                    line += pitch << 2;
                }

                width = (int32_t)step;
                block += step << 2;
                rest -= step;
            } while (x < right);
        }

        rows_left -= step;
        row += row_step;
        top = next_top;
    } while (top < bottom);

    return 0;
}

/* XORs the low 24 bits of pixels in a clamped rectangular region. */
GAME_FN(0x498570, THISCALL, uint32_t, Canvas_InvertRect, (uint8_t *self, int32_t *inRect)) {
    int32_t rect[4];
    int32_t *clip = (int32_t *)CALL(Canvas_ClipRect, self, rect, inRect);
    int32_t x1 = clip[0];
    int32_t y1 = clip[1];
    int32_t x2 = clip[2];
    int32_t y2 = clip[3];

    uint32_t bounds = CALL(Canvas_GetBounds, self);
    int32_t pitch = *(int32_t *)(uintptr_t)(bounds + 8);
    uint32_t pixels = CALL(Canvas_GetPixels, self);

    if (y1 < y2) {
        uint32_t rows = (uint32_t)y2 - (uint32_t)y1;
        uint32_t row_bytes = (uint32_t)pitch << 2;
        uint32_t *pix = (uint32_t *)(pixels + ((uint32_t)y1 * (uint32_t)pitch + (uint32_t)x1) * 4u);

        do {
            if (x1 < x2) {
                uint32_t cols = (uint32_t)x2 - (uint32_t)x1;
                uint32_t *p = pix;
                do {
                    *p ^= 0x00ffffffu;
                    p++;
                } while (--cols != 0);
            }
            pix = (uint32_t *)((uint8_t *)pix + row_bytes);
        } while (--rows != 0);
    }

    return 0;
}

/* remaps the 24-bit pixels of a clamped rectangle through a seed-derived palette */
GAME_FN(0x498600, THISCALL, uint32_t, Canvas_ScaleRectColors,
        (uint8_t *self, uint32_t seed, int32_t *rect_in)) {
    int32_t out[4];
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, self, out, rect_in);

    int32_t x0 = rect[0];
    int32_t y0 = rect[1];
    int32_t x1 = rect[2];
    int32_t y1 = rect[3];

    uint32_t bounds = CALL(Canvas_GetBounds, self);
    uint32_t pitch = *(uint32_t *)(uintptr_t)(bounds + 8);
    uint32_t pixels = CALL(Canvas_GetPixels, self);

    uint32_t *palette = Canvas_RemapTable;

    if (Canvas_RemapLevel != seed) {
        uint32_t acc = 0;
        for (uint32_t i = 0; i < 256; i++) {
            palette[i] = acc >> 8;
            acc += seed;
        }
        Canvas_RemapLevel = seed;
    }

    if (y0 >= y1)
        return 0;

    uint32_t row = pixels + ((uint32_t)y0 * pitch + (uint32_t)x0) * 4;
    uint32_t row_step = pitch * 4;
    uint32_t rows = (uint32_t)y1 - (uint32_t)y0;

    do {
        if (x0 < x1) {
            uint32_t *p = (uint32_t *)(uintptr_t)row;
            uint32_t cols = (uint32_t)x1 - (uint32_t)x0;
            do {
                uint32_t value = *p;
                uint32_t mapped = (palette[(value >> 16) & 0xff] << 8) + palette[(value >> 8) & 0xff];
                *p = (mapped << 8) + palette[value & 0xff];
                p++;
            } while (--cols != 0);
        }
        row += row_step;
    } while (--rows != 0);

    return 0;
}

/* clamps the rect to the canvas's clip rect and blends a masked add over the region; returns 1 if empty/invalid */
GAME_FN(0x49b540, THISCALL, int32_t, Canvas_AddColorRect, (Canvas *self, uint32_t mask, const int32_t *rect)) {
    if (rect == NULL) {
        self->src_left = self->clip_left;
        self->src_top = self->clip_top;
        self->src_right = self->clip_right;
        self->src_bottom = self->clip_bottom;
    } else {
        self->src_left = rect[0];
        self->src_top = rect[1];
        self->src_right = rect[2];
        self->src_bottom = rect[3];
        if (self->src_left > self->src_right) return 1;
    }

    if ((int32_t)((uint32_t)self->clip_left - (uint32_t)self->src_left) > 0) self->src_left = self->clip_left;
    if ((int32_t)((uint32_t)self->clip_top - (uint32_t)self->src_top) > 0) self->src_top = self->clip_top;
    if ((int32_t)((uint32_t)self->src_right - (uint32_t)self->clip_right) > 0) self->src_right = self->clip_right;
    if ((int32_t)((uint32_t)self->src_bottom - (uint32_t)self->clip_bottom) > 0) self->src_bottom = self->clip_bottom;

    if (self->src_left >= self->src_right) return 1;
    if (self->src_top >= self->src_bottom) return 1;

    /* never zero here; counted down like the original, even if the difference overflows */
    uint32_t width = (uint32_t)self->src_right - (uint32_t)self->src_left;
    uint32_t height = (uint32_t)self->src_bottom - (uint32_t)self->src_top;
    uint32_t pitch = (uint32_t)self->pitch;
    uint8_t *row = (uint8_t *)self->pixels
                 + ((uint32_t)self->pitch * (uint32_t)self->src_top)
                 + (uint32_t)self->src_left * 4u;

    do {
        uint32_t *pixel = (uint32_t *)row;
        uint32_t count = width;
        do {
            uint32_t color = *pixel;
            uint32_t overflow = ((color & mask) << 1) + ((color ^ mask) & 0xfefefefe);
            overflow &= 0x1010100;
            overflow >>= 8;
            overflow += 0x7f7f7f;
            uint32_t carry = overflow ^ 0x7f7f7f;
            *pixel = ((color + mask) - carry) | carry;
            pixel++;
        } while (--count);
        row += pitch;
    } while (--height);
    return 0;
}

typedef struct BlitSurface BlitSurface;

struct BlitSurface {
    uint8_t  unk00[0x08]; /* 0x00 */
    uint8_t *base;        /* 0x08 */
    int32_t  rect[4];     /* 0x0c left/top/right/bottom */
    uint8_t  unk1c[0x0c]; /* 0x1c */
    int32_t  pitch;       /* 0x28 */
    uint8_t  unk2c[0x3c]; /* 0x2c */
    int32_t  clip[4];     /* 0x68 */
};
_Static_assert(offsetof(BlitSurface, base) == 0x08 &&
               offsetof(BlitSurface, rect) == 0x0c &&
               offsetof(BlitSurface, pitch) == 0x28 &&
               offsetof(BlitSurface, clip) == 0x68, "BlitSurface");

/* fills the clipped rectangle of a surface's pixels by blending them with a color */
GAME_FN(0x49b6a0, THISCALL, uint32_t, Canvas_SubColorRect,
        (BlitSurface *self, uint32_t color, const int32_t *clipIn)) {
    int32_t *clip = self->clip;

    if (clipIn == NULL) {
        clip[0] = self->rect[0];
        clip[1] = self->rect[1];
        clip[2] = self->rect[2];
        clip[3] = self->rect[3];
    } else {
        clip[0] = clipIn[0];
        clip[1] = clipIn[1];
        clip[2] = clipIn[2];
        clip[3] = clipIn[3];
        if (clip[0] > clip[2]) return 1;
    }

    if ((int32_t)((uint32_t)self->rect[0] - (uint32_t)clip[0]) > 0) clip[0] = self->rect[0];
    if ((int32_t)((uint32_t)self->rect[1] - (uint32_t)clip[1]) > 0) clip[1] = self->rect[1];
    if ((int32_t)((uint32_t)clip[2] - (uint32_t)self->rect[2]) > 0) clip[2] = self->rect[2];
    if ((int32_t)((uint32_t)clip[3] - (uint32_t)self->rect[3]) > 0) clip[3] = self->rect[3];

    if (clip[0] >= clip[2]) return 1;
    if (clip[1] >= clip[3]) return 1;

    uint32_t width  = (uint32_t)clip[2] - (uint32_t)clip[0];
    uint32_t height = (uint32_t)clip[3] - (uint32_t)clip[1];
    uint32_t pitch  = (uint32_t)self->pitch;
    uint32_t gap    = pitch - width * 4;
    uint32_t addr   = pitch * (uint32_t)clip[1] + (uint32_t)clip[0] * 4 + (uint32_t)(uintptr_t)self->base;
    uint32_t rows   = height;

    do {
        uint32_t count = width;
        do {
            uint32_t pixel = *(uint32_t *)(uintptr_t)addr;
            uint32_t borrow = (((pixel & ~color) << 1) + ((pixel ^ ~color) & 0xfefefe)) & 0x1010100;
            borrow = ((borrow >> 8) + 0x7f7f7f) ^ 0x7f7f7f;
            *(uint32_t *)(uintptr_t)addr = (color | borrow) - (pixel | borrow);
            addr += 4;
        } while (--count != 0);
        addr += gap;
    } while (--rows != 0);

    return 0;
}

/* applies a mapped alpha/palette conversion to a clamped rectangle of a surface */
GAME_FN(0x4a0750, THISCALL, uint32_t, Canvas_ScaleAlpha, (Canvas *self, uint32_t level, int32_t *in_rect)) {
    if (level == 0x100) {
        return 0;
    }

    int32_t *out = (int32_t *)((uint8_t *)guest_frame() + 0x18);
    int32_t *rect = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, self, out, in_rect);

    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];

    uint32_t bounds = CALL(Canvas_GetBounds, self);
    uint32_t stride = *(uint32_t *)(uintptr_t)(bounds + 8);
    uint32_t base = CALL(Canvas_GetPixels, self);

    uint32_t *table = &GAME_VAR(uint32_t, ADDR(Canvas_ScaleAlphaTable));

    if (Canvas_ScaleAlphaLevel != level) {
        Canvas_ScaleAlphaLevel = level;
        uint32_t step = level << 16;
        uint32_t acc = 0;
        for (uint32_t i = 0; i < 256; ++i) {
            table[i] = acc & 0xff000000;
            acc += step;
        }
    }

    if (top < bottom) {
        uint32_t row_stride = stride * 4;
        uint32_t offset = ((uint32_t)top * stride + (uint32_t)left) * 4;
        uint32_t row = base + offset;
        uint32_t height = (uint32_t)bottom - (uint32_t)top;

        for (uint32_t y = height; y != 0; --y) {
            if (left < right) {
                uint32_t width = (uint32_t)right - (uint32_t)left;
                uint32_t *pixel = (uint32_t *)(uintptr_t)row;

                for (uint32_t x = width; x != 0; --x) {
                    uint32_t value = *pixel;
                    uint32_t mapped = table[value >> 24] + (value & 0x00ffffff);
                    *pixel++ = mapped;
                }
            }
            row += row_stride;
        }
    }

    return 0;
}

typedef struct Area {
    int32_t left, top, right, bottom;
} Area;

/* sets a picture part's transparency from another picture's lowest byte: up to low it's from_alpha, from high
 * on it's to_alpha, and in between it moves from one to the other. Returns 1 if their sizes differ */
GAME_FN(0x4a0840, THISCALL, uint32_t, Canvas_SetAlphaFromMask,
    (uint8_t *self, uint8_t *mask, int low, int high, int from_alpha, int to_alpha, uint32_t part)) {
    uint32_t *table = (uint32_t *)ADDR(Canvas_MaskAlphaTable);
    uint8_t *mask_bounds = (uint8_t *)CALL(Canvas_GetBounds, FIELD(uint32_t, mask, 8));
    uint8_t *self_bounds = (uint8_t *)CALL(Canvas_GetBounds, self);
    if (FIELD(int, mask_bounds, 8) != FIELD(int, self_bounds, 8)) return 1;
    mask_bounds = (uint8_t *)CALL(Canvas_GetBounds, FIELD(uint32_t, mask, 8));
    self_bounds = (uint8_t *)CALL(Canvas_GetBounds, self);
    if (FIELD(int, mask_bounds, 0xc) != FIELD(int, self_bounds, 0xc)) return 1;

    Area clipped;
    Area area = *(Area *)CALL(Canvas_ClipRect, self, &clipped, part);

    Area *bounds = (Area *)CALL(Canvas_GetBounds, self);
    int width = bounds->right;

    uint32_t *values = (uint32_t *)CALL(Canvas_GetPixels, FIELD(uint32_t, mask, 8));
    uint32_t *pixels = (uint32_t *)CALL(Canvas_GetPixels, self);

    for (int i = 0; i <= low && i < 256; i++)
        table[i] = (uint32_t)from_alpha << 24;
    for (int i = low + 1 < 0 ? 0 : low + 1, step = 1; i < high && i < 256; i++, step++)
        table[i] = (uint32_t)((int)((uint32_t)(to_alpha - from_alpha) * step) / (high - low) + from_alpha) << 24;
    for (int i = high < 0 ? 0 : high; i < 256; i++)
        table[i] = (uint32_t)to_alpha << 24;

    for (int y = area.top; y < area.bottom; y++)
        for (int x = area.left; x < area.right; x++)
            pixels[y * width + x] = table[values[y * width + x] & 0xff] + (pixels[y * width + x] & 0xffffff);
    return 0;
}

/* copies a clamped rect from srcImg's surface to this surface, adding a palette-derived top byte to each pixel */
typedef struct BlitRect {
    int32_t x0; /* 0x00 */
    int32_t y0; /* 0x04 */
    int32_t x1; /* 0x08 */
    int32_t y1; /* 0x0c */
} BlitRect;
_Static_assert(offsetof(BlitRect, y0) == 4 && offsetof(BlitRect, x1) == 8 && offsetof(BlitRect, y1) == 0xc, "BlitRect");

typedef struct SrcImage {
    uint32_t unk00; /* 0x00 */
    uint32_t unk04; /* 0x04 */
    uint8_t *surf;  /* 0x08 */
} SrcImage;
_Static_assert(offsetof(SrcImage, surf) == 8, "SrcImage");

/* what Canvas_GetBounds points at: left and top, then the size (right and bottom) */
typedef struct BoundsInfo {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t width;  /* 0x08 */
    int32_t height; /* 0x0c */
} BoundsInfo;
_Static_assert(offsetof(BoundsInfo, width) == 8 && offsetof(BoundsInfo, height) == 0xc, "BoundsInfo");

GAME_FN(0x4a0a20, THISCALL, uint32_t, Canvas_CopyWithScaledAlpha,
        (uint8_t *self, SrcImage *srcImg, int32_t tintStep, int32_t *clipRect))
{
    BoundsInfo *srcBounds = (BoundsInfo *)(uintptr_t)CALL(Canvas_GetBounds, srcImg->surf);
    BoundsInfo *dstBounds = (BoundsInfo *)(uintptr_t)CALL(Canvas_GetBounds, self);
    if (srcBounds->width != dstBounds->width)
        return 1;

    srcBounds = (BoundsInfo *)(uintptr_t)CALL(Canvas_GetBounds, srcImg->surf);
    dstBounds = (BoundsInfo *)(uintptr_t)CALL(Canvas_GetBounds, self);
    if (srcBounds->height != dstBounds->height)
        return 1;

    BlitRect out = {0, 0, 0, 0};
    BlitRect *rect = (BlitRect *)(uintptr_t)CALL(Canvas_ClipRect, self, &out, clipRect);
    int32_t x0 = rect->x0;
    int32_t y0 = rect->y0;
    int32_t x1 = rect->x1;
    int32_t y1 = rect->y1;

    dstBounds = (BoundsInfo *)(uintptr_t)CALL(Canvas_GetBounds, self);
    int32_t width = dstBounds->width;

    uint32_t srcPixels = CALL(Canvas_GetPixels, srcImg->surf);
    uint8_t *frame = (uint8_t *)guest_frame();
    FIELD(uint32_t, frame, 0x38) = srcPixels;

    uint32_t dstPixels = CALL(Canvas_GetPixels, self);
    uint32_t lastTint = Canvas_CopyAlphaLevel;
    FIELD(uint32_t, frame, 0x30) = dstPixels;

    if (lastTint != (uint32_t)tintStep) {
        Canvas_CopyAlphaLevel = (uint32_t)tintStep;
        uint32_t acc = 0;
        uint32_t step = (uint32_t)tintStep << 16;
        for (uint32_t i = 0; i < 256; i++) {
            Canvas_CopyAlphaTable[i] = acc & 0xff000000u;
            acc += step;
        }
    }

    if (y0 < y1) {
        uint32_t rows = (uint32_t)y1 - (uint32_t)y0;
        uint32_t pixelIndex = (uint32_t)y0 * (uint32_t)width + (uint32_t)x0;
        uint32_t dst = dstPixels + pixelIndex * 4;
        uint32_t delta = srcPixels - dstPixels;
        uint32_t rowBytes = (uint32_t)width * 4;
        FIELD(uint32_t, frame, 0x34) = rowBytes;
        FIELD(uint32_t, frame, 0x30) = delta;
        do {
            if (x0 < x1) {
                uint32_t *src = (uint32_t *)(uintptr_t)(dst + delta);
                uint32_t *dest = (uint32_t *)(uintptr_t)dst;
                uint32_t count = (uint32_t)x1 - (uint32_t)x0;
                do {
                    uint32_t pixel = *src++;
                    *dest++ = Canvas_CopyAlphaTable[pixel >> 24] + (pixel & 0xffffffu);
                } while (--count != 0);
            }
            dst += rowBytes;
            rows--;
        } while (rows != 0);
    }
    return 0;
}

/* clamps a rectangle and flips the top byte of every pixel inside it */
GAME_FN(0x4a4a00, THISCALL, uint32_t, Canvas_InvertAlpha, (Canvas *self, int32_t *in_rect)) {
    int32_t clip[4];
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, self, clip, in_rect);
    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];
    int32_t *bounds = (int32_t *)CALL(Canvas_GetBounds, self);
    uint32_t stride = (uint32_t)bounds[2];
    uint32_t base = CALL(Canvas_GetPixels, self);

    if (top < bottom) {
        uint32_t row_bytes = stride * 4u;
        uint32_t row_addr = base + ((uint32_t)top * stride + (uint32_t)left) * 4u;
        uint32_t rows = (uint32_t)bottom - (uint32_t)top;
        do {
            if (left < right) {
                uint32_t cols = (uint32_t)right - (uint32_t)left;
                uint32_t *pixel = (uint32_t *)(uintptr_t)row_addr;
                do {
                    *pixel ^= 0xff000000u;
                    pixel++;
                } while (--cols != 0);
            }
            row_addr += row_bytes;
            rows--;
        } while (rows != 0);
    }
    return 0;
}

GAME_EMPTY_INIT(0x4a4a90, Canvas_StaticInit6)
GAME_EMPTY_INIT(0x4a4ac0, Canvas_StaticInit7)
