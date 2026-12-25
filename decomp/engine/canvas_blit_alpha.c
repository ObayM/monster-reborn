/* Drawing with per pixel alpha */
#include "../types/canvas.h"
#include "../pixels.h"

/* Blits the source image into this canvas' pixel buffer, skipping every pixel whose low 24 bits
   match the key colour: a straight copy when self->unscaled is 1, otherwise a fixed point scaled
   copy driven by the x/y accumulator fields that Canvas_ClipBlit prepared. */
typedef struct SrcImage SrcImage;

typedef struct RenderObj RenderObj;

typedef struct RenderCtx RenderCtx;

struct SrcImage {
    uint8_t pad00[8];
    uint32_t pixels;     /* 0x08 pixel data base address */
    uint8_t pad0c[0x1c];
    int32_t stride;      /* 0x28 source row stride */
    uint8_t pad2c[0x24];
    uint32_t key_color;  /* 0x50 transparent/key color */
};
_Static_assert(offsetof(SrcImage, pixels) == 8 && offsetof(SrcImage, stride) == 0x28 &&
               offsetof(SrcImage, key_color) == 0x50, "SrcImage");

struct RenderObj {
    uint8_t pad00[8];
    SrcImage *canvas;    /* 0x08 */
};
_Static_assert(offsetof(RenderObj, canvas) == 8, "RenderObj");

struct RenderCtx {
    uint8_t pad00[8];
    uint32_t base;       /* 0x08 destination buffer base address */
    uint8_t pad0c[0x1c];
    int32_t pitch;       /* 0x28 destination row stride */
    uint8_t pad2c[0x3c];
    int32_t src_left;    /* 0x68 */
    int32_t src_top;     /* 0x6c */
    int32_t src_right;   /* 0x70 */
    uint8_t pad74[4];
    int32_t dst_left;    /* 0x78 */
    int32_t dst_top;     /* 0x7c */
    int32_t dst_right;   /* 0x80 */
    int32_t dst_bottom;  /* 0x84 */
    uint8_t pad88;
    uint8_t unscaled;    /* 0x89 */
    uint8_t pad8a[2];
    uint32_t x_error;    /* 0x8c */
    uint32_t x_add;      /* 0x90 */
    uint32_t x_wrap;     /* 0x94 */
    int32_t x_step;      /* 0x98 */
    uint32_t y_error;    /* 0x9c */
    uint32_t y_add;      /* 0xa0 */
    uint32_t y_wrap;     /* 0xa4 */
    int32_t y_step;      /* 0xa8 */
};
_Static_assert(offsetof(RenderCtx, base) == 0x08 && offsetof(RenderCtx, pitch) == 0x28 &&
               offsetof(RenderCtx, src_left) == 0x68 && offsetof(RenderCtx, src_top) == 0x6c &&
               offsetof(RenderCtx, src_right) == 0x70 && offsetof(RenderCtx, dst_left) == 0x78 &&
               offsetof(RenderCtx, dst_top) == 0x7c && offsetof(RenderCtx, dst_right) == 0x80 &&
               offsetof(RenderCtx, dst_bottom) == 0x84 && offsetof(RenderCtx, unscaled) == 0x89 &&
               offsetof(RenderCtx, x_error) == 0x8c && offsetof(RenderCtx, x_add) == 0x90 &&
               offsetof(RenderCtx, x_wrap) == 0x94 && offsetof(RenderCtx, x_step) == 0x98 &&
               offsetof(RenderCtx, y_error) == 0x9c && offsetof(RenderCtx, y_add) == 0xa0 &&
               offsetof(RenderCtx, y_wrap) == 0xa4 && offsetof(RenderCtx, y_step) == 0xa8, "RenderCtx");

GAME_FN(0x4a0b80, THISCALL, uint32_t, Canvas_DrawRgbKeyed,
        (RenderCtx *self, RenderObj *source_ref, uint32_t dst_x, uint32_t dst_y, uint32_t src_rect,
         uint32_t dst_size, uint32_t clip_rect))
{
    SrcImage *source;
    uint32_t width, height;
    int32_t src_pitch;
    uint32_t src_row_step, dst_row_step;
    uint32_t src_base, dst_base;

    source = source_ref->canvas;
    if (CALL(Canvas_ClipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0)
        return 0;

    width = (uint32_t)self->dst_right - (uint32_t)self->dst_left;
    height = (uint32_t)self->dst_bottom - (uint32_t)self->dst_top;
    src_pitch = source->stride;

    src_row_step = (uint32_t)src_pitch + (uint32_t)self->src_left * 4 - (uint32_t)self->src_right * 4;
    dst_row_step = (uint32_t)self->pitch - width * 4;
    src_base = source->pixels + (uint32_t)self->src_top * (uint32_t)src_pitch + (uint32_t)self->src_left * 4;
    dst_base = self->base + (uint32_t)self->pitch * (uint32_t)self->dst_top + (uint32_t)self->dst_left * 4;

    if (self->unscaled == 1) {
        uint32_t key_color = source->key_color;
        uint32_t src = src_base;
        uint32_t dst = dst_base;
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                src += 4;
                pixel &= 0xffffff;
                if (pixel != key_color)
                    *(uint32_t *)dst = pixel;
                dst += 4;
                cols--;
            } while (cols != 0);
            dst += dst_row_step;
            src += src_row_step;
            rows--;
        } while (rows != 0);
        return 0;
    }

    {
        uint32_t key_color = source->key_color;
        uint32_t x_acc_base = self->x_error;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;
        uint32_t x_step_bytes = (uint32_t)self->x_step * 4;
        uint32_t y_row_add = (uint32_t)self->y_step * (uint32_t)src_pitch;
        uint32_t y_acc = self->y_error;
        uint32_t src = src_base;
        uint32_t dst = dst_base;
        uint32_t rows = height;
        do {
            uint32_t row_start = src;
            uint32_t x_acc = x_acc_base;
            uint32_t cols = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                src += x_step_bytes;
                pixel &= 0xffffff;
                if (pixel != key_color)
                    *(uint32_t *)dst = pixel;
                dst += 4;
                {
                    uint32_t next_x = x_acc + x_add;
                    uint32_t wrapped = (next_x < x_acc);
                    x_acc = next_x;
                    if (wrapped) {
                        src += 4;
                        x_acc -= x_wrap;
                    }
                }
                cols--;
            } while (cols != 0);
            dst += dst_row_step;
            src = row_start + y_row_add;
            {
                uint32_t next_y = y_acc + y_add;
                uint32_t wrapped = (next_y < y_acc);
                y_acc = next_y;
                if (wrapped) {
                    src += (uint32_t)src_pitch;
                    y_acc -= y_wrap;
                }
            }
            rows--;
        } while (rows != 0);
    }
    return 0;
}

/* Copies a rectangle of pixels from a source surface to the destination surface, applying a 24-bit mask. */
GAME_FN(0x4a0d40, THISCALL, uint32_t, Canvas_DrawRgb, (Canvas *self, CanvasRef *srcRef, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    Canvas *source = srcRef->canvas;
    if (CALL(Canvas_ClipBlit, self, srcRef, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t sourcePitch = source->pitch;
    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;

    uint32_t dstStride = self->pitch - (width << 2);
    uint32_t srcStride = sourcePitch - (self->src_right << 2) + (self->src_left << 2);

    uint32_t src = self->src_top * sourcePitch + (uint32_t)source->pixels + (self->src_left << 2);
    uint32_t dst = self->pitch * self->dst_top + (self->dst_left << 2) + (uint32_t)self->pixels;

    uint32_t mask = 0xffffff;

    if (self->unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                dst += 4;
                pixel &= mask;
                src += 4;
                *(uint32_t *)(dst - 4) = pixel;
            } while (--cols != 0);
            dst += dstStride;
            src += srcStride;
        } while (--rows != 0);
    } else {
        uint32_t xError = self->x_error;
        uint32_t xAdd = self->x_add;
        uint32_t xWrap = self->x_wrap;
        uint32_t srcXStep = self->x_step << 2;
        uint32_t yError = self->y_error;
        uint32_t yAdd = self->y_add;
        uint32_t yWrap = self->y_wrap;
        uint32_t srcYStep = self->y_step * sourcePitch;
        uint32_t rows = height;

        do {
            uint32_t rowStart = src;
            uint32_t xErrorRow = xError;
            uint32_t cols = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                src += srcXStep;
                pixel &= mask;
                *(uint32_t *)dst = pixel;
                dst += 4;

                uint32_t sum = xErrorRow + xAdd;
                if (sum < xErrorRow) {
                    src += 4;
                    xErrorRow = sum - xWrap;
                } else {
                    xErrorRow = sum;
                }
            } while (--cols != 0);

            src = rowStart + srcYStep;
            dst += dstStride;

            uint32_t sum = yError + yAdd;
            if (sum < yError) {
                src += sourcePitch;
                yError = sum - yWrap;
            } else {
                yError = sum;
            }
        } while (--rows != 0);
    }

    return 0;
}

/* blends one source pixel over the destination, each channel weighted by the source alpha */
static uint32_t BlendPixel(uint32_t src, uint32_t dst)
{
    uint32_t alpha = src & 0xff000000u;
    uint32_t spread = (alpha >> 24) + (alpha >> 16) + (alpha >> 8);

    uint32_t src_weight = spread & 0x00ff00ffu;
    if (src_weight == 0x00ff00ffu) {
        src_weight = 0x01000100u;
    }

    uint32_t dst_weight = ~spread & 0x00ff00ffu;
    if (dst_weight == 0x00ff00ffu) {
        dst_weight = 0x01000100u;
    }

    uint32_t weights = (dst_weight & 0x01ff0000u) | (src_weight & 0x1ffu);

    uint64_t product = (uint64_t)(((src >> 8) | (src << 24)) & 0xff0000ffu) * src_weight;
    uint32_t src_part = ((uint32_t)product & 0xff00u) | ((uint32_t)(product >> 32) >> 16);

    uint32_t green = ((src & 0x00ff0000u) >> 16) | ((dst & 0x00ff0000u) << 8);
    product = (uint64_t)green * weights;
    uint32_t green_carry = (uint32_t)(product >> 32) & 0xff0000u;
    uint32_t mid_part = ((uint32_t)product & 0xff00u) << 8;

    uint32_t src_mixed = mid_part | src_part;

    product = (uint64_t)(((dst >> 8) | (dst << 24)) & 0xff0000ffu) * dst_weight;
    uint32_t dst_mixed = ((uint32_t)product & 0xff00u)
                       | ((uint32_t)(product >> 32) >> 16)
                       | green_carry;

    uint32_t carry = (((src_mixed & dst_mixed) << 1) + ((src_mixed ^ dst_mixed) & 0x00fefefeu))
                   & 0x01010100u;
    carry = ((carry >> 8) + 0x7f7f7fu) ^ 0x7f7f7fu;
    return ((src_mixed + dst_mixed) - carry) | carry;
}

/* blends a possibly scaled source pixel block into the destination surface */
GAME_FN(0x4a0ee0, THISCALL, uint32_t, Canvas_DrawAlpha,
        (Canvas *self, CanvasRef *ref, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    Canvas *image = ref->canvas;

    if (CALL(Canvas_ClipBlit, self, ref, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t stride = image->pitch;
    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;

    uint32_t src_row_skip = stride - (self->src_right << 2) + (self->src_left << 2);
    uint32_t dst_row_skip = self->pitch - (width << 2);

    uint8_t *src = (uint8_t *)image->pixels + self->src_top * stride + (self->src_left << 2);
    uint8_t *dst = (uint8_t *)self->pixels + self->pitch * self->dst_top + (self->dst_left << 2);

    if (self->unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                src += 4;
                *(uint32_t *)dst = BlendPixel(pixel, *(uint32_t *)dst);
                dst += 4;
            } while (--cols != 0);

            dst += dst_row_skip;
            src += src_row_skip;
        } while (--rows != 0);
    } else {
        uint32_t x_err = self->x_error;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t x_step = self->x_step << 2;
        uint32_t y_err = self->y_error;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;
        uint32_t y_row = self->y_step * stride;

        uint32_t rows = height;
        do {
            uint8_t *row_src = src;
            uint32_t x_run = x_err;
            uint32_t cols = width;

            do {
                uint32_t pixel = *(uint32_t *)src;
                src += x_step;
                *(uint32_t *)dst = BlendPixel(pixel, *(uint32_t *)dst);
                dst += 4;

                uint32_t next = x_run + x_add;
                if (next < x_run) {
                    src += 4;
                    next -= x_wrap;
                }
                x_run = next;
            } while (--cols != 0);

            src = row_src;
            dst += dst_row_skip;
            src += y_row;

            uint32_t next = y_err + y_add;
            if (next < y_err) {
                src += stride;
                next -= y_wrap;
            }
            y_err = next;
        } while (--rows != 0);
    }

    return 0;
}

/* Blends one pixel: the source and destination channels are weighted through the three
 * tables and the two sums are added with per-byte saturation. */
static uint32_t alpha_blend_pixel(uint32_t src, uint32_t dst, uint32_t dst_weight,
                                  uint32_t src_weight, uint32_t mix_weight)
{
    uint32_t src_word = ((src >> 8) & 0xff) | (src << 24);
    uint64_t src_product = (uint64_t)src_word * (uint64_t)src_weight;
    uint32_t src_part = ((uint32_t)src_product & 0xff00) | ((uint32_t)(src_product >> 32) >> 24);

    uint32_t mix_word = ((src >> 16) & 0xff) | (((dst >> 16) & 0xff) << 24);
    uint64_t mix_product = (uint64_t)mix_word * (uint64_t)mix_weight;
    uint32_t mix_part = (((uint32_t)mix_product & 0xff00) << 8) | src_part;
    uint32_t mix_high = (((uint32_t)(mix_product >> 32)) & 0xff000000) >> 8;

    uint32_t dst_word = ((dst >> 8) & 0xff) | (dst << 24);
    uint64_t dst_product = (uint64_t)dst_word * (uint64_t)dst_weight;
    uint32_t dst_part = ((uint32_t)dst_product & 0xff00) | ((uint32_t)(dst_product >> 32) >> 24) | mix_high;

    uint32_t total = mix_part + dst_part;
    uint32_t carry = ((dst_part & mix_part) << 1) + ((dst_part ^ mix_part) & 0xfefefe);
    carry &= 0x1010100;
    carry >>= 8;
    uint32_t sat = (carry + 0x7f7f7f) ^ 0x7f7f7f;
    return (total - sat) | sat;
}

/* Blends the clipped source rectangle onto this canvas through three 256-entry weight
 * tables built from the two colors; steps the pointers plainly or by the stretch
 * fractions, depending on the unscaled flag. */
GAME_FN(0x4a12a0, THISCALL, uint32_t, Canvas_DrawAlphaMix,
        (Canvas *self, CanvasRef *source_ref, uint32_t dst_x, uint32_t dst_y, uint32_t mix_color,
         uint32_t add_color, uint32_t src_rect, uint32_t dst_size, uint32_t clip_rect))
{
    uint32_t source_ptr = FIELD(uint32_t, source_ref, 0x8);
    Canvas *source = (Canvas *)(uintptr_t)source_ptr;

    if (CALL(Canvas_ClipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0) {
        return 0;
    }

    uint32_t dst_pitch = self->pitch;
    uint32_t src_pitch = source->pitch;
    uint32_t src_pixels = (uint32_t)source->pixels;

    uint32_t rows = self->dst_bottom - self->dst_top;
    uint32_t cols = self->dst_right - self->dst_left;
    uint32_t dst_row_rest = dst_pitch - cols * 4;

    uint32_t dst_base = dst_pitch * self->dst_top + self->dst_left * 4 + (uint32_t)self->pixels;
    uint32_t src_base = self->src_top * src_pitch + src_pixels + self->src_left * 4;

    uint32_t *dst_weights = (uint32_t *)(uintptr_t)ADDR(Canvas_AlphaMixTable3);
    uint32_t *src_weights = (uint32_t *)(uintptr_t)ADDR(Canvas_AlphaMixTable2);
    uint32_t *mix_weights = (uint32_t *)(uintptr_t)0x5f5534;

    uint32_t inv_red = 0xff - (mix_color >> 16);
    uint32_t inv_green = 0xff - ((mix_color >> 8) & 0xff);
    uint32_t inv_blue = 0xff - (mix_color & 0xff);
    uint32_t add_green = (add_color >> 8) & 0xff;
    uint32_t add_blue = add_color & 0xff;
    uint32_t add_red = add_color >> 16;

    uint32_t acc_inv_red = 0, acc_add_blue = 0, acc_add_green = 0;
    uint32_t acc_add_red = 0, acc_inv_blue = 0, acc_inv_green = 0;
    for (uint32_t i = 0; i < 0x100; i++) {
        /* the last entry gets one extra step, so alpha 255 uses the full weight */
        if (i == 0xff) {
            acc_inv_red += inv_red;
            acc_inv_green += inv_green;
            acc_inv_blue += inv_blue;
            acc_add_red += add_red;
            acc_add_green += add_green;
            acc_add_blue += add_blue;
        }
        dst_weights[i] = ((~(acc_inv_blue >> 8)) << 24) | ((~(acc_inv_green >> 8)) & 0xff);
        src_weights[i] = ((acc_add_blue >> 8) << 24) | (acc_add_green >> 8);
        mix_weights[i] = ((~(acc_inv_red >> 8)) << 24) | (acc_add_red >> 8);

        acc_inv_red += inv_red;
        acc_inv_green += inv_green;
        acc_inv_blue += inv_blue;
        acc_add_red += add_red;
        acc_add_green += add_green;
        acc_add_blue += add_blue;
    }

    if (self->unscaled == 1) {
        uint32_t *src = (uint32_t *)(uintptr_t)src_base;
        uint32_t *dst = (uint32_t *)(uintptr_t)dst_base;
        uint32_t src_row_rest = src_pitch - self->src_right * 4 + self->src_left * 4;

        uint32_t rows_left = rows;
        do {
            uint32_t cols_left = cols;
            do {
                uint32_t src_pixel = *src;
                uint32_t alpha = src_pixel >> 24;
                uint32_t dst_weight = dst_weights[alpha];
                uint32_t src_weight = src_weights[alpha];
                uint32_t mix_weight = mix_weights[alpha];
                src++;
                uint32_t dst_pixel = *dst;
                *dst = alpha_blend_pixel(src_pixel, dst_pixel, dst_weight, src_weight, mix_weight);
                dst++;
                cols_left--;
            } while (cols_left != 0);

            dst = (uint32_t *)(uintptr_t)((uintptr_t)dst + dst_row_rest);
            src = (uint32_t *)(uintptr_t)((uintptr_t)src + src_row_rest);
            rows_left--;
        } while (rows_left != 0);
    } else {
        uint32_t x_step = self->x_step * 4;
        uint32_t x_frac_start = self->x_error;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_frac_start = self->y_error;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;
        uint32_t src_row_step = self->y_step * src_pitch;
        uint32_t src_row_extra = src_pitch;

        uint32_t *src = (uint32_t *)(uintptr_t)src_base;
        uint32_t *dst = (uint32_t *)(uintptr_t)dst_base;
        uint32_t x_frac = x_frac_start;
        uint32_t y_frac = y_frac_start;

        uint32_t rows_left = rows;
        do {
            uint32_t *row_src = src;
            x_frac = x_frac_start;
            uint32_t cols_left = cols;
            do {
                uint32_t src_pixel = *src;
                uint32_t alpha = src_pixel >> 24;
                uint32_t dst_weight = dst_weights[alpha];
                uint32_t src_weight = src_weights[alpha];
                uint32_t mix_weight = mix_weights[alpha];
                src = (uint32_t *)(uintptr_t)((uintptr_t)src + x_step);
                uint32_t dst_pixel = *dst;
                *dst = alpha_blend_pixel(src_pixel, dst_pixel, dst_weight, src_weight, mix_weight);
                dst++;

                uint32_t prev = x_frac;
                x_frac += x_add;
                if (x_frac < prev) {
                    src = (uint32_t *)(uintptr_t)((uintptr_t)src + 4);
                    x_frac -= x_wrap;
                }
                cols_left--;
            } while (cols_left != 0);

            src = row_src;
            dst = (uint32_t *)(uintptr_t)((uintptr_t)dst + dst_row_rest);
            src = (uint32_t *)(uintptr_t)((uintptr_t)src + src_row_step);

            uint32_t prev = y_frac;
            y_frac += y_add;
            if (y_frac < prev) {
                src = (uint32_t *)(uintptr_t)((uintptr_t)src + src_row_extra);
                y_frac -= y_wrap;
            }
            rows_left--;
        } while (rows_left != 0);
    }

    return 0;
}

/* Blits a rectangular tile from an image descriptor into a destination buffer,
   handling transparency and two possible coordinate-stepping modes. */
static uint32_t rd32(uint32_t a) { return *(const uint32_t *)(uintptr_t)a; }

static void wr32(uint32_t a, uint32_t v) { *(uint32_t *)(uintptr_t)a = v; }

static uint8_t rd8(uint32_t a) { return *(const uint8_t *)(uintptr_t)a; }

GAME_FN(0x4a3910, THISCALL, uint32_t, Canvas_DrawKeepAlphaKeyed,
        (uint32_t self, uint32_t src_ref, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7)) {
    uint32_t src_img = rd32(src_ref + 8);
    if (CALL(Canvas_ClipBlit, self, src_ref, p3, p4, p5, p6, p7) != 0)
        return 0;

    uint32_t width = rd32(self + 0x80) - rd32(self + 0x78);
    uint32_t height = rd32(self + 0x84) - rd32(self + 0x7c);
    uint32_t img_pitch = rd32(src_img + 0x28);
    uint32_t dst_row_jump = rd32(self + 0x28) - (width << 2);
    uint32_t src_row_jump = (rd32(self + 0x68) << 2) - (rd32(self + 0x70) << 2) + img_pitch;
    uint32_t src_start = rd32(self + 0x6c) * img_pitch + rd32(src_img + 8) + (rd32(self + 0x68) << 2);
    uint32_t dst_start = rd32(self + 0x28) * rd32(self + 0x7c) + (rd32(self + 0x78) << 2) + rd32(self + 8);

    if (rd8(self + 0x89) == 1) {
        uint32_t key = rd32(src_img + 0x50);
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t rows_left = height;
        do {
            uint32_t cols_left = width;
            do {
                uint32_t color = rd32(src);
                src += 4;
                if (color != key) {
                    uint32_t under = rd32(dst);
                    key = under & 0xff000000;
                    wr32(dst, (color & 0xffffff) | key);
                }
                dst += 4;
            } while (--cols_left != 0);
            dst += dst_row_jump;
            src += src_row_jump;
        } while (--rows_left != 0);
    } else {
        uint32_t x_error = rd32(self + 0x8c);
        uint32_t x_add = rd32(self + 0x90);
        uint32_t x_wrap = rd32(self + 0x94);
        uint32_t x_step = rd32(self + 0x98) << 2;
        uint32_t y_error = rd32(self + 0x9c);
        uint32_t y_add = rd32(self + 0xa0);
        uint32_t y_wrap = rd32(self + 0xa4);
        uint32_t y_step = rd32(self + 0xa8) * img_pitch;
        uint32_t key = rd32(src_img + 0x50);
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t rows_left = height;
        do {
            uint32_t row_src = src;
            uint32_t x_err = x_error;
            uint32_t cols_left = width;
            do {
                uint32_t color = rd32(src);
                src += x_step;
                if (color != key) {
                    uint32_t under = rd32(dst);
                    wr32(dst, (color & 0xffffff) | (under & 0xff000000));
                }
                dst += 4;
                uint32_t next = x_err + x_add;
                if (next < x_err) {
                    src += 4;
                    x_err = next - x_wrap;
                } else {
                    x_err = next;
                }
            } while (--cols_left != 0);
            src = row_src;
            dst += dst_row_jump;
            src += y_step;
            uint32_t next = y_error + y_add;
            if (next < y_error) {
                src += img_pitch;
                y_error = next - y_wrap;
            } else {
                y_error = next;
            }
        } while (--rows_left != 0);
    }
    return 0;
}

/* one pixel: the colour of from, the alpha that to already has */
static inline void keep_alpha(uint8_t *to, const uint8_t *from) {
    uint32_t color = *(const uint32_t *)from;
    *(uint32_t *)to = (color & 0xffffff) | (*(uint32_t *)to & 0xff000000u);
}

/* blits the source rectangle over the destination, keeping the alpha byte of every destination pixel */
GAME_FN(0x4a3ae0, THISCALL, uint32_t, Canvas_DrawKeepAlpha,
        (Canvas *self, CanvasRef *source, uint32_t dst_x, uint32_t dst_y, uint32_t *src_rect,
         uint32_t *dst_size, uint32_t *clip_rect))
{
    Canvas *src = source->canvas;
    if (CALL(Canvas_ClipBlit, self, source, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0)
        return 0;

    uint32_t src_pitch = src->pitch;
    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t src_left = self->src_left * 4;
    uint32_t src_right = self->src_right * 4;

    uint32_t src_gap = src_pitch - src_right + src_left;
    uint32_t dst_gap = self->pitch - width * 4;
    uint8_t *from = (uint8_t *)src->pixels + self->src_top * src_pitch + src_left;
    uint8_t *to = (uint8_t *)self->pixels + self->pitch * self->dst_top + self->dst_left * 4;

    if (self->unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                keep_alpha(to, from);
                from += 4;
                to += 4;
            } while (--cols != 0);
            to += dst_gap;
            from += src_gap;
        } while (--rows != 0);
        return 0;
    }

    /* stretched: the errors wrap around when it is time to step one pixel or row further */
    uint32_t row_step = self->y_step * src_pitch;
    uint32_t col_step = self->x_step * 4;
    uint32_t x_start = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_error = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;

    uint32_t rows = height;
    do {
        uint8_t *row = from;
        uint32_t x_error = x_start;
        uint32_t cols = width;
        do {
            keep_alpha(to, from);
            from += col_step;
            to += 4;
            uint32_t next = x_error + x_add;
            if (next < x_error) {
                from += 4;
                next -= x_wrap;
            }
            x_error = next;
        } while (--cols != 0);
        from = row;
        to += dst_gap;
        from += row_step;
        uint32_t next = y_error + y_add;
        if (next < y_error) {
            from += src_pitch;
            next -= y_wrap;
        }
        y_error = next;
    } while (--rows != 0);
    return 0;
}
