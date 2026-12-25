/* Mirrored drawing with alpha */
#include "../types/canvas.h"
#include "../pixels.h"

/* blits a rectangle between two canvases reading the source right to left, skipping pixels that match the source's key color */
GAME_FN(0x4a1770, THISCALL, uint32_t, Canvas_FlipRgbKeyed, (
    Canvas *self, CanvasRef *source, int32_t dst_x, int32_t dst_y,
    int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *src_canvas = source->canvas;
    if (CALL(Canvas_ClipFlipBlit, self, source, dst_x, dst_y, src_rect, dst_size, clip) != 0) {
        return 0;
    }

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_gap = self->pitch - width * 4;
    uint32_t src_stride = src_canvas->pitch;

    uint32_t *dst = (uint32_t *)((uint8_t *)self->pixels
        + self->pitch * (uint32_t)self->dst_top + (uint32_t)self->dst_left * 4);
    uint8_t *src = (uint8_t *)src_canvas->pixels
        + self->src_top * src_stride + (uint32_t)self->src_right * 4;
    uint32_t key_color = src_canvas->key_color;

    if (self->unscaled == 1) {
        /* down one row, back to the row's right end */
        uint32_t src_next_row = src_stride
            + ((uint32_t)self->src_right - (uint32_t)self->src_left) * 4;
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t color = *(uint32_t *)(src - 4) & 0xffffff;
                src -= 4;
                if (color != key_color) {
                    *dst = color;
                }
                dst++;
                cols--;
            } while (cols != 0);
            dst = (uint32_t *)((uint8_t *)dst + dst_gap);
            src += src_next_row;
            rows--;
        } while (rows != 0);
        return 0;
    }

    uint32_t src_x_step = (0u - (uint32_t)self->x_step) << 2;
    uint32_t src_row_step = (uint32_t)self->y_step * src_stride;
    uint32_t x_err = self->x_error;
    uint32_t y_err = self->y_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;

    uint32_t rows = height;
    do {
        uint8_t *row_start = src;
        uint32_t err = x_err;
        uint32_t cols = width;
        do {
            uint32_t color = *(uint32_t *)(src - 4) & 0xffffff;
            src += src_x_step;
            if (color != key_color) {
                *dst = color;
            }
            dst++;
            uint32_t next = err + x_add;
            if (next < err) {
                src -= 4;
                next -= x_wrap;
            }
            err = next;
            cols--;
        } while (cols != 0);
        src = row_start + src_row_step;
        dst = (uint32_t *)((uint8_t *)dst + dst_gap);
        uint32_t next = y_err + y_add;
        if (next < y_err) {
            src += src_stride;
            next -= y_wrap;
        }
        y_err = next;
        rows--;
    } while (rows != 0);

    return 0;
}

static uint32_t Sub4a1920_Load32(uint32_t addr) {
    return *(const uint32_t *)(uintptr_t)addr;
}

static void Sub4a1920_Store32(uint32_t addr, uint32_t val) {
    *(uint32_t *)(uintptr_t)addr = val;
}

/* copies the source pixels right to left, clearing the top byte of each one */
GAME_FN(0x4a1920, THISCALL, uint32_t, Canvas_FlipRgb, (Canvas *self, CanvasRef *source_ref, int32_t dst_x, int32_t dst_y, int32_t *src_rect, int32_t *dst_size, int32_t *clip)) {
    Canvas *source = source_ref->canvas;
    uint32_t result = CALL(Canvas_ClipFlipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip);
    if (result != 0) {
        return 0;
    }

    uint32_t rows = self->dst_bottom - self->dst_top;
    uint32_t cols = self->dst_right - self->dst_left;
    uint32_t pitch = self->pitch;
    uint32_t dst_row_padding = pitch - (cols << 2);
    uint32_t source_pitch = source->pitch;
    uint32_t src_right = self->src_right;
    uint32_t src_start = self->src_top * source_pitch + src_right * 4 + (uint32_t)(uintptr_t)source->pixels;
    uint32_t dst_start = pitch * self->dst_top + self->dst_left * 4 + (uint32_t)(uintptr_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t src_left = self->src_left;
        uint32_t src_span = ((src_left << 30) - src_left) + src_right;
        uint32_t src_row_advance = source_pitch + (src_span << 2);
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t rows_left = rows;
        do {
            uint32_t cols_left = cols;
            do {
                uint32_t pixel = Sub4a1920_Load32(src - 4);
                src -= 4;
                Sub4a1920_Store32(dst, pixel & 0xffffff);
                dst += 4;
                cols_left--;
            } while (cols_left != 0);
            dst += dst_row_padding;
            src += src_row_advance;
            rows_left--;
        } while (rows_left != 0);
    } else {
        uint32_t x_step = self->x_step;
        uint32_t src_back = (0u - x_step) << 2;
        uint32_t src_row_advance = self->y_step * source_pitch;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t x_error = self->x_error;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;
        uint32_t dst = dst_start;
        uint32_t y_acc = self->y_error;
        uint32_t src_row_base = src_start;
        uint32_t rows_left = rows;
        do {
            uint32_t src = src_row_base;
            uint32_t x_acc = x_error;
            uint32_t cols_left = cols;
            do {
                uint32_t pixel = Sub4a1920_Load32(src - 4);
                src += src_back;
                pixel &= 0xffffff;
                Sub4a1920_Store32(dst, pixel);
                dst += 4;
                uint32_t x_sum = x_acc + x_add;
                uint32_t x_carry = (x_sum < x_acc);
                x_acc = x_sum;
                if (x_carry) {
                    src -= 4;
                    x_acc -= x_wrap;
                }
                cols_left--;
            } while (cols_left != 0);
            dst += dst_row_padding;
            uint32_t next_row_base = src_row_base + src_row_advance;
            uint32_t y_sum = y_acc + y_add;
            uint32_t y_carry = (y_sum < y_acc);
            y_acc = y_sum;
            if (y_carry) {
                next_row_base += source_pitch;
                y_acc -= y_wrap;
            }
            src_row_base = next_row_base;
            rows_left--;
        } while (rows_left != 0);
    }
    return 0;
}

/* blends one pixel: every channel becomes src*alpha/256 + dst*(255-alpha)/256, capped at 255 */
static uint32_t BlendPixel(uint32_t src, uint32_t dst)
{
    uint32_t alpha = src & 0xff000000u;
    uint32_t alpha2 = alpha;
    uint32_t alpha3 = alpha;

    alpha >>= 24;
    alpha2 >>= 16;
    alpha3 >>= 8;
    alpha = alpha + alpha2 + alpha3;

    /* each channel's weight, 255 clamped up to 256 so a full channel survives the >> 8 */
    uint32_t src_weight = alpha & 0x00ff00ffu;
    if (src_weight == 0x00ff00ffu)
        src_weight = 0x01000100u;

    uint32_t dst_weight = ~alpha & 0x00ff00ffu;
    if (dst_weight == 0x00ff00ffu)
        dst_weight = 0x01000100u;

    uint32_t mix = (dst_weight & 0x01ff0000u) | (src_weight & 0x000001ffu);

    /* channel bytes parked far apart, so the partial products never overlap */
    uint32_t src_rot8 = (src >> 8) | (src << 24);
    uint32_t red_pair = ((src & 0x00ff0000u) >> 16) | ((dst & 0x00ff0000u) << 8);

    uint64_t prod1 = (uint64_t)(src_rot8 & 0xff0000ffu) * src_weight;
    uint32_t low1 = (uint32_t)prod1 & 0x0000ff00u;
    uint32_t high1 = (uint32_t)(prod1 >> 32);
    high1 >>= 16;
    uint32_t weighted1 = low1 | high1;

    uint64_t prod2 = (uint64_t)red_pair * mix;
    uint32_t low2 = ((uint32_t)prod2 & 0x0000ff00u) << 8;
    uint32_t high2 = (uint32_t)(prod2 >> 32) & 0x00ff0000u;
    uint32_t left = low2 | weighted1;

    uint32_t dst_rot8 = (dst >> 8) | (dst << 24);
    uint32_t dst_part = dst_rot8 & 0xff0000ffu;

    uint64_t prod3 = (uint64_t)dst_part * dst_weight;
    uint32_t low3 = (uint32_t)prod3 & 0x0000ff00u;
    uint32_t high3 = (uint32_t)(prod3 >> 32);
    high3 >>= 16;
    uint32_t right = low3 | high3 | high2;

    /* per byte, left + right with 0xff where the byte overflowed */
    uint32_t carry = (right & left) << 1;
    carry += (right ^ left) & 0xfefefeu;
    carry &= 0x01010100u;
    carry >>= 8;
    carry += 0x7f7f7fu;
    carry ^= 0x7f7f7fu;

    uint32_t out = (left + right) - carry;
    out |= carry;
    return out;
}

/* alpha-blends a horizontally mirrored rectangle of one canvas into another */
GAME_FN(0x4a1ad0, THISCALL, uint32_t, Canvas_FlipAlpha,
        (Canvas *self, CanvasRef *src_ref, int32_t dst_x, int32_t dst_y,
         int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *src = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t rows = self->dst_bottom - self->dst_top;
    uint32_t columns = self->dst_right - self->dst_left;
    uint32_t stride = self->pitch;
    uint32_t dst_row = self->dst_top;
    uint32_t dst_column = self->dst_left;
    uint32_t dst_row_adj = stride - (columns << 2);
    uint32_t src_column = self->src_right;
    uint32_t src_pitch = src->pitch;
    uint32_t src_row = self->src_top;

    uint32_t src_base = (src_row * src_pitch) + (src_column << 2) + (uint32_t)src->pixels;
    uint32_t dst_base = (stride * dst_row) + (dst_column << 2) + (uint32_t)self->pixels;

    uint8_t mode = self->unscaled;
    uint32_t src_addr;
    uint32_t dst_addr;

    if (mode == 1) {
        uint32_t src_left = self->src_left;
        uint32_t span = (src_left << 30) - src_left + src_column;
        uint32_t src_row_adj = src_pitch + (span << 2);

        src_addr = src_base;
        dst_addr = dst_base;
        uint32_t outer = rows;
        do {
            uint32_t inner = columns;
            do {
                src_addr -= 4;
                uint32_t src_pixel = *(uint32_t *)src_addr;
                uint32_t dst_pixel = *(uint32_t *)dst_addr;
                *(uint32_t *)dst_addr = BlendPixel(src_pixel, dst_pixel);
                dst_addr += 4;
            } while (--inner != 0);

            dst_addr += dst_row_adj;
            src_addr += src_row_adj;
        } while (--outer != 0);
    } else {
        uint32_t src_step = (0u - self->x_step) << 2;
        uint32_t src_row_adj = self->y_step * src_pitch;
        uint32_t x_error_start = self->x_error;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_error = self->y_error;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;

        src_addr = src_base;
        dst_addr = dst_base;
        uint32_t outer = rows;
        do {
            uint32_t row_start = src_addr;
            uint32_t x_error = x_error_start;
            uint32_t inner = columns;
            do {
                uint32_t src_pixel = *(uint32_t *)(src_addr - 4);
                src_addr += src_step;

                uint32_t dst_pixel = *(uint32_t *)dst_addr;
                *(uint32_t *)dst_addr = BlendPixel(src_pixel, dst_pixel);
                dst_addr += 4;

                uint32_t old_x_error = x_error;
                x_error += x_add;
                if (x_error < old_x_error) {
                    src_addr -= 4;
                    x_error -= x_wrap;
                }
            } while (--inner != 0);

            src_addr = row_start;
            dst_addr += dst_row_adj;
            src_addr += src_row_adj;

            uint32_t old_y_error = y_error;
            y_error += y_add;
            if (y_error < old_y_error) {
                src_addr += src_pitch;
                y_error -= y_wrap;
            }
        } while (--outer != 0);
    }

    return 0;
}

/* reads one unaligned pixel */
static uint32_t ReadPixel(uint32_t addr) {
    return *(uint32_t *)(uintptr_t)addr;
}

static void WritePixel(uint32_t addr, uint32_t pixel) {
    *(uint32_t *)(uintptr_t)addr = pixel;
}

/* half of the table-scaled source color plus the table-scaled destination color, rounded up per byte */
static uint32_t FlipAlphaMix_BlendPixel(uint32_t px, uint32_t dest, uint32_t src_weight, uint32_t dest_weight, uint32_t green_weight) {
    uint32_t src_ends = ((px >> 8) | (px << 24)) & 0xff0000ffu;
    uint64_t prod = (uint64_t)src_ends * (uint64_t)src_weight;
    uint32_t scaled_ends = ((uint32_t)prod & 0xff00u) | ((uint32_t)(prod >> 32) >> 24);

    uint32_t greens = ((px & 0xff0000u) >> 16) | ((dest & 0xff0000u) << 8);
    prod = (uint64_t)greens * (uint64_t)green_weight;
    uint32_t src_part = (((uint32_t)prod & 0xff00u) << 8) | scaled_ends;
    uint32_t dest_part = ((uint32_t)(prod >> 32) & 0xff000000u) >> 8;

    uint32_t dest_ends = ((dest >> 8) | (dest << 24)) & 0xff0000ffu;
    prod = (uint64_t)dest_ends * (uint64_t)dest_weight;
    uint32_t dest_sum = (((uint32_t)prod & 0xff00u) | ((uint32_t)(prod >> 32) >> 24)) | dest_part;

    uint32_t both = (src_part & dest_sum) << 1;
    uint32_t either = (src_part ^ dest_sum) & 0xfefefeu;
    uint32_t carry = ((both + either) & 0x1010100u) >> 8;
    uint32_t round = (carry + 0x7f7f7fu) ^ 0x7f7f7fu;
    return ((src_part + dest_sum) - round) | round;
}

/* draws the source rectangle over the destination right to left, blending every pixel through
 * three 256-entry weight tables built from two colors */
GAME_FN(0x4a1ea0, THISCALL, uint32_t, Canvas_FlipAlphaMix,
        (Canvas *self, CanvasRef *src_ref, int32_t dst_x, int32_t dst_y,
         uint32_t color_a, uint32_t color_b, int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *src = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t dst_bottom = self->dst_bottom;
    uint32_t src_left = self->src_left;
    uint32_t dst_top = self->dst_top;
    uint32_t dst_left = self->dst_left;
    uint32_t dst_right = self->dst_right;
    uint32_t src_right = self->src_right;
    uint32_t pitch = self->pitch;
    uint32_t src_top = self->src_top;
    uint32_t dest_pixels = (uint32_t)self->pixels;

    uint32_t src_pitch = src->pitch;
    uint32_t src_pixels = (uint32_t)src->pixels;

    uint32_t rows = dst_bottom - dst_top;
    uint32_t cols = dst_right - dst_left;
    uint32_t src_row_width = ((src_left << 30) - src_left + src_right) << 2;
    uint32_t dst_row_skip = pitch - (cols << 2);

    /* the source is walked right to left, so it starts one pixel before its right edge */
    uint32_t src_base = src_pixels + src_top * src_pitch + src_right * 4;
    uint32_t dst_base = dest_pixels + pitch * dst_top + dst_left * 4;

    /* three 256-entry blend tables in static memory */
    uint32_t *t5_table = (uint32_t *)0x5f5134u;
    uint32_t *t4_table = (uint32_t *)0x5f4d34u;
    uint32_t *t9_table = (uint32_t *)0x5f4934u;

    uint32_t t9_high_step = 0xffu - (color_a >> 16);
    uint32_t t5_low_step = 0xffu - ((color_a >> 8) & 0xffu);
    uint32_t t5_high_step = 0xffu - (color_a & 0xffu);
    uint32_t t9_low_step = color_b >> 16;
    uint32_t t4_low_step = (color_b >> 8) & 0xffu;
    uint32_t t4_high_step = color_b & 0xffu;

    /* each entry is an 8.8 ramp of its step; entry 0xff gets one extra step to reach full strength */
    uint32_t t9_high = 0;
    uint32_t t5_low = 0;
    uint32_t t5_high = 0;
    uint32_t t9_low = 0;
    uint32_t t4_low = 0;
    uint32_t t4_high = 0;
    for (uint32_t i = 0; i < 0x100; i++) {
        if (i == 0xff) {
            t9_high += t9_high_step;
            t5_low += t5_low_step;
            t5_high += t5_high_step;
            t9_low += t9_low_step;
            t4_low += t4_low_step;
            t4_high += t4_high_step;
        }
        t5_table[i] = ((~(t5_low >> 8)) & 0xffu) | ((~(t5_high >> 8)) << 24);
        t4_table[i] = ((t4_high & 0xffffff00u) << 16) | (t4_low >> 8);
        t9_table[i] = ((~(t9_high >> 8)) << 24) | (t9_low >> 8);

        t9_high += t9_high_step;
        t5_low += t5_low_step;
        t5_high += t5_high_step;
        t9_low += t9_low_step;
        t4_low += t4_low_step;
        t4_high += t4_high_step;
    }

    if (self->unscaled == 1) {
        uint32_t row_stride = src_row_width + src->pitch;
        uint32_t src_p = src_base;
        uint32_t dst_p = dst_base;
        uint32_t rows_left = rows;
        do {
            uint32_t cols_left = cols;
            do {
                uint32_t px = ReadPixel(src_p - 4);
                uint32_t idx = px >> 24;
                uint32_t t4 = t4_table[idx];
                uint32_t t5 = t5_table[idx];
                uint32_t t9 = t9_table[idx];
                src_p -= 4;
                uint32_t dest = ReadPixel(dst_p);
                uint32_t blended = FlipAlphaMix_BlendPixel(px, dest, t4, t5, t9);
                WritePixel(dst_p, blended);
                dst_p += 4;
            } while (--cols_left != 0);
            dst_p += dst_row_skip;
            src_p += row_stride;
        } while (--rows_left != 0);
    } else {
        uint32_t y_step = self->y_step;
        uint32_t x_step = self->x_step;
        uint32_t scaled_pitch = src->pitch;
        uint32_t x_step4 = (0u - x_step) << 2;
        uint32_t x_acc = self->x_error;
        uint32_t y_acc = self->y_error;
        uint32_t x_inc = self->x_add;
        uint32_t y_inc = self->y_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_wrap = self->y_wrap;
        uint32_t row_stride = y_step * scaled_pitch;
        uint32_t src_p = src_base;
        uint32_t dst_p = dst_base;
        uint32_t y_pos = y_acc;
        uint32_t rows_left = rows;
        do {
            uint32_t row_start = src_p;
            uint32_t x_pos = x_acc;
            uint32_t cols_left = cols;
            do {
                uint32_t px = ReadPixel(src_p - 4);
                uint32_t idx = px >> 24;
                uint32_t t4 = t4_table[idx];
                uint32_t t5 = t5_table[idx];
                uint32_t t9 = t9_table[idx];
                src_p += x_step4;
                uint32_t dest = ReadPixel(dst_p);
                uint32_t blended = FlipAlphaMix_BlendPixel(px, dest, t4, t5, t9);
                WritePixel(dst_p, blended);
                dst_p += 4;
                uint32_t next = x_pos + x_inc;
                if (next < x_pos) {
                    src_p -= 4;
                    next -= x_wrap;
                }
                x_pos = next;
            } while (--cols_left != 0);
            src_p = row_start;
            dst_p += dst_row_skip;
            src_p += row_stride;
            uint32_t next = y_pos + y_inc;
            if (next < y_pos) {
                src_p += scaled_pitch;
                next -= y_wrap;
            }
            y_pos = next;
        } while (--rows_left != 0);
    }
    return 0;
}

/* Copies a rectangular pixel region from a source surface into this surface, with
   color-key transparency, using either a simple stride or a fractional-stepped sampler. */
GAME_FN(0x4a3c90, THISCALL, uint32_t, Canvas_FlipKeepAlphaKeyed, (Canvas *self, CanvasRef *src_ref, uint32_t p1, uint32_t p2, uint32_t p3, int32_t *p4, int32_t *p5)) {
    Canvas *src = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, p1, p2, p3, p4, p5) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_gap = self->pitch - (width << 2);
    uint32_t src_pitch = src->pitch;
    uint32_t src_addr = self->src_top * src_pitch + self->src_right * 4 + (uint32_t)src->pixels;
    uint32_t dst_addr = self->pitch * self->dst_top + self->dst_left * 4 + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t key = src->key_color;
        uint32_t src_left = self->src_left;
        uint32_t src_right = self->src_right;
        uint32_t row_jump = src_pitch + (((src_left << 30) - src_left + src_right) << 2);
        uint32_t src_ptr = src_addr;
        uint32_t dst_ptr = dst_addr;
        uint32_t match = key;
        do {
            uint32_t count = width;
            do {
                uint32_t val = *(volatile uint32_t *)(src_ptr - 4);
                src_ptr -= 4;
                /* the match value is replaced with the destination's alpha byte, as in the original */
                if (val != match) {
                    uint32_t old = *(volatile uint32_t *)dst_ptr;
                    match = old & 0xff000000u;
                    *(volatile uint32_t *)dst_ptr = (val & 0x00ffffffu) | match;
                }
                dst_ptr += 4;
            } while (--count != 0);
            dst_ptr += dst_gap;
            src_ptr += row_jump;
        } while (--height != 0);
    } else {
        uint32_t back_step = (uint32_t)(0u - self->x_step) << 2;
        uint32_t row_step = self->y_step * src_pitch;
        uint32_t col_frac = self->x_error;
        uint32_t row_frac = self->y_error;
        uint32_t col_add = self->x_add;
        uint32_t row_add = self->y_add;
        uint32_t col_wrap = self->x_wrap;
        uint32_t row_wrap = self->y_wrap;
        uint32_t key = src->key_color;
        uint32_t src_ptr = src_addr;
        uint32_t dst_ptr = dst_addr;
        do {
            uint32_t row_start = src_ptr;
            uint32_t frac = col_frac;
            uint32_t count = width;
            do {
                uint32_t val = *(volatile uint32_t *)(src_ptr - 4);
                src_ptr += back_step;
                if (val != key) {
                    uint32_t old = *(volatile uint32_t *)dst_ptr;
                    *(volatile uint32_t *)dst_ptr = (val & 0x00ffffffu) | (old & 0xff000000u);
                }
                dst_ptr += 4;
                uint32_t sum = frac + col_add;
                if (sum < frac) {
                    src_ptr -= 4;
                    frac = sum - col_wrap;
                } else {
                    frac = sum;
                }
            } while (--count != 0);
            src_ptr = row_start;
            dst_ptr += dst_gap;
            src_ptr += row_step;
            uint32_t sum = row_frac + row_add;
            if (sum < row_frac) {
                src_ptr += src_pitch;
                row_frac = sum - row_wrap;
            } else {
                row_frac = sum;
            }
        } while (--height != 0);
    }
    return 0;
}

static uint32_t read32(uint32_t addr) { return *(uint32_t *)addr; }

static void write32(uint32_t addr, uint32_t val) { *(uint32_t *)addr = val; }

static unsigned char read8(uint32_t addr) { return *(unsigned char *)addr; }

/* blits the source rectangle mirrored left to right, keeping the destination pixel's alpha byte; returns 0 */
GAME_FN(0x4a3e60, THISCALL, uint32_t, Canvas_FlipKeepAlpha, (void *self, void *src_ref, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    uint32_t self_addr = (uint32_t)self;
    uint32_t src_ref_addr = (uint32_t)src_ref;
    uint32_t source = read32(src_ref_addr + 8);

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t dst_bottom = read32(self_addr + 0x84);
    uint32_t dst_left = read32(self_addr + 0x78);
    uint32_t dst_right = read32(self_addr + 0x80);
    uint32_t dst_top = read32(self_addr + 0x7c);
    uint32_t height = dst_bottom - dst_top;
    uint32_t width = dst_right - dst_left;
    uint32_t dst_pitch = read32(self_addr + 0x28);
    uint32_t dst_advance = dst_pitch - (width << 2);
    uint32_t src_right = read32(self_addr + 0x70);
    uint32_t src_top = read32(self_addr + 0x6c);
    uint32_t src_pitch = read32(source + 0x28);
    uint32_t src_pixels = read32(source + 8);
    uint32_t dst_start = dst_pitch * dst_top + dst_left * 4u + read32(self_addr + 8);
    uint32_t src_start = src_top * src_pitch + src_right * 4u + src_pixels;
    unsigned char unscaled = read8(self_addr + 0x89);

    if (unscaled == 1) {
        uint32_t src_left = read32(self_addr + 0x68);
        uint32_t row_skip = (src_left << 30) - src_left + src_right;
        uint32_t row_advance = src_pitch + row_skip * 4u;
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t rows = height;

        do {
            uint32_t cols = width;
            do {
                uint32_t color = read32(src - 4);
                src -= 4;
                uint32_t dst_color = read32(dst);
                write32(dst, (color & 0x00ffffffu) | (dst_color & 0xff000000u));
                dst += 4;
                cols--;
            } while (cols != 0);

            dst += dst_advance;
            src += row_advance;
            rows--;
        } while (rows != 0);
    } else {
        uint32_t x_step = read32(self_addr + 0x98);
        uint32_t y_step = read32(self_addr + 0xa8);
        uint32_t x_error = read32(self_addr + 0x8c);
        uint32_t y_error = read32(self_addr + 0x9c);
        uint32_t x_add = read32(self_addr + 0x90);
        uint32_t y_add = read32(self_addr + 0xa0);
        uint32_t x_wrap = read32(self_addr + 0x94);
        uint32_t y_wrap = read32(self_addr + 0xa4);
        uint32_t col_step = (0u - x_step) << 2;
        uint32_t row_step = y_step * src_pitch;
        uint32_t y_acc = y_error;
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t rows = height;

        do {
            uint32_t row_src = src;
            uint32_t x_acc = x_error;
            uint32_t cols = width;

            do {
                uint32_t color = read32(src - 4);
                src += col_step;
                uint32_t dst_color = read32(dst);
                write32(dst, (color & 0x00ffffffu) | (dst_color & 0xff000000u));
                dst += 4;

                uint32_t x_next = x_acc + x_add;
                uint32_t x_carry = x_next < x_acc;
                x_acc = x_next;
                if (x_carry) {
                    src -= 4;
                    x_acc -= x_wrap;
                }
                cols--;
            } while (cols != 0);

            src = row_src + row_step;
            dst += dst_advance;

            uint32_t y_next = y_acc + y_add;
            uint32_t y_carry = y_next < y_acc;
            y_acc = y_next;
            if (y_carry) {
                src += src_pitch;
                y_acc -= y_wrap;
            }
            rows--;
        } while (rows != 0);
    }

    return 0;
}
