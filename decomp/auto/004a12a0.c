#include "../types/canvas.h"
#include "../pixels.h"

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
