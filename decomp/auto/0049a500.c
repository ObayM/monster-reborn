#include "../types/canvas.h"
#include "../pixels.h"

/* blends one source pixel into a destination pixel, byte by byte, with the two weight colors */
static uint32_t BlendPixel_49a500(uint32_t src, uint32_t dst, uint32_t src_weight, uint32_t dst_weight, uint32_t mix_weight)
{
    uint32_t src_rot = ((src >> 8) | (src << 24)) & 0xff0000ffu;
    uint32_t mix = ((src & 0xff0000u) >> 16) | ((dst & 0xff0000u) << 8);

    uint64_t prod = (uint64_t)src_rot * (uint64_t)src_weight;
    uint32_t src_sum = ((uint32_t)prod & 0xff00u) | ((uint32_t)(prod >> 32) >> 24);

    prod = (uint64_t)mix * (uint64_t)mix_weight;
    src_sum = (((uint32_t)prod & 0xff00u) << 8) | src_sum;
    uint32_t carry = ((uint32_t)(prod >> 32) & 0xff000000u) >> 8;

    uint32_t dst_rot = ((dst >> 8) | (dst << 24)) & 0xff0000ffu;
    prod = (uint64_t)dst_rot * (uint64_t)dst_weight;
    uint32_t dst_sum = (((uint32_t)prod & 0xff00u) | ((uint32_t)(prod >> 32) >> 24)) | carry;

    uint32_t half = ((src_sum & dst_sum) << 1) + ((src_sum ^ dst_sum) & 0xfefefeu);
    half &= 0x01010100u;
    half >>= 8;
    half += 0x7f7f7fu;
    half ^= 0x7f7f7fu;

    return ((src_sum + dst_sum) - half) | half;
}

/* color-keyed mix blit of a horizontally mirrored block of pixels, scaled or not */
GAME_FN(0x49a500, THISCALL, uint32_t, Canvas_FlipMixKeyed,
        (Canvas *self, CanvasRef *src_ref, int32_t dst_x, int32_t dst_y, uint32_t weight_dst,
         uint32_t weight_src, int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *source = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t dst_left = self->dst_left;
    uint32_t dst_right = self->dst_right;
    uint32_t dst_bottom = self->dst_bottom;
    uint32_t width = dst_right - dst_left;
    uint32_t dst_top = self->dst_top;
    uint32_t height = dst_bottom - dst_top;
    uint32_t dst_pitch = self->pitch;
    uint32_t dst_row = dst_pitch * dst_top;
    uint32_t width_bytes = width << 2;
    uint32_t dst_row_gap = dst_pitch - width_bytes;

    uint32_t src_pitch = source->pitch;
    uint32_t src_top = self->src_top;
    uint32_t src_row = src_top * src_pitch;
    uint32_t src_right = self->src_right;
    uint32_t src_start = src_row + (src_right << 2) + (uint32_t)source->pixels;

    /* the left edge is read a second time, as the original does */
    uint32_t dst_left_again = self->dst_left;
    uint32_t dst_start = dst_row + (dst_left_again << 2) + (uint32_t)self->pixels;

    uint8_t unscaled = self->unscaled;

    if (unscaled == 1) {
        uint32_t key = source->key_color;
        uint32_t src_left = self->src_left;

        /* (src_left << 30) - src_left, doubled up, moves the source pointer back one row width */
        uint32_t back = (src_left << 30) - src_left;
        back += src_right;
        uint32_t src_row_step = src_pitch + (back << 2);

        uint32_t src_weight = ((weight_src >> 8) | (weight_src << 24)) & 0xff0000ffu;
        uint32_t dst_weight = ((weight_dst >> 8) | (weight_dst << 24)) & 0xff0000ffu;
        uint32_t mix_weight = ((weight_src & 0xff0000u) >> 16) | ((weight_dst & 0xff0000u) << 8);

        uint32_t src_ptr = src_start;
        uint32_t dst_ptr = dst_start;
        uint32_t pixels_left = width;
        uint32_t rows_left = height;

        do {
            do {
                uint32_t src = *(uint32_t *)(src_ptr - 4);
                src_ptr -= 4;

                if (src != key) {
                    uint32_t dst = *(uint32_t *)dst_ptr;
                    *(uint32_t *)dst_ptr = BlendPixel_49a500(src, dst, src_weight, dst_weight, mix_weight);
                }

                dst_ptr += 4;
            } while (--pixels_left != 0);

            dst_ptr += dst_row_gap;
            src_ptr += src_row_step;
            pixels_left = width;
        } while (--rows_left != 0);

        return 0;
    }

    uint32_t y_step = self->y_step;
    uint32_t x_step = self->x_step;
    uint32_t src_back_step = (0u - x_step) << 2;
    uint32_t src_row_step = y_step * src_pitch;

    uint32_t x_error = self->x_error;
    uint32_t y_error = self->y_error;
    uint32_t x_add = self->x_add;
    uint32_t y_add = self->y_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_wrap = self->y_wrap;
    uint32_t key = source->key_color;

    uint32_t src_weight = ((weight_src >> 8) | (weight_src << 24)) & 0xff0000ffu;
    uint32_t dst_weight = ((weight_dst >> 8) | (weight_dst << 24)) & 0xff0000ffu;
    uint32_t mix_weight = ((weight_src & 0xff0000u) >> 16) | ((weight_dst & 0xff0000u) << 8);

    uint32_t src_ptr = src_start;
    uint32_t dst_ptr = dst_start;
    uint32_t y_run = y_error;
    uint32_t pixels_left = width;
    uint32_t rows_left = height;

    do {
        uint32_t row_src = src_ptr;
        uint32_t x_run = x_error;

        do {
            uint32_t src = *(uint32_t *)(src_ptr - 4);
            src_ptr += src_back_step;

            if (src != key) {
                uint32_t dst = *(uint32_t *)dst_ptr;
                *(uint32_t *)dst_ptr = BlendPixel_49a500(src, dst, src_weight, dst_weight, mix_weight);
            }

            dst_ptr += 4;

            uint32_t old_x_run = x_run;
            x_run += x_add;
            if (x_run < old_x_run) {
                src_ptr -= 4;
                x_run -= x_wrap;
            }
        } while (--pixels_left != 0);

        src_ptr = row_src;
        dst_ptr += dst_row_gap;
        src_ptr += src_row_step;
        pixels_left = width;

        uint32_t old_y_run = y_run;
        y_run += y_add;
        if (y_run < old_y_run) {
            src_ptr += src_pitch;
            y_run -= y_wrap;
        }
    } while (--rows_left != 0);

    return 0;
}
