#include "../decomp.h"

/* Blends the source bitmap into this canvas mirrored left to right, skipping the key color. Always returns 0. */
GAME_FN(0x49a140, THISCALL, uint32_t, Canvas_FlipHalfKeyed,
        (uint8_t *self, uint32_t source_ref, uint32_t dst_x, uint32_t dst_y, uint32_t src_rect,
         uint32_t dst_size, uint32_t clip))
{
    uint32_t source_obj = *(uint32_t *)(source_ref + 8); /* captured before the call, as in the original */

    if (CALL(Canvas_ClipFlipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t width = *(uint32_t *)(self + 0x80) - *(uint32_t *)(self + 0x78);
    uint32_t height = *(uint32_t *)(self + 0x84) - *(uint32_t *)(self + 0x7c);
    uint32_t dst_pitch = *(uint32_t *)(self + 0x28);
    uint32_t src_top = *(uint32_t *)(self + 0x6c);
    uint32_t src_right = *(uint32_t *)(self + 0x70);
    uint32_t dst_left = *(uint32_t *)(self + 0x78);
    uint32_t dst_top = *(uint32_t *)(self + 0x7c);
    uint32_t src_pitch = *(uint32_t *)(source_obj + 0x28);

    uint32_t dst_row_adjust = dst_pitch - width * 4;
    uint32_t dst = dst_pitch * dst_top + dst_left * 4 + *(uint32_t *)(self + 8);
    uint32_t src = src_top * src_pitch + src_right * 4 + *(uint32_t *)(source_obj + 8);

    if (*(uint8_t *)(self + 0x89) == 1) {
        uint32_t key_color = *(uint32_t *)(source_obj + 0x50);
        uint32_t src_left = *(uint32_t *)(self + 0x68);
        uint32_t src_row_step = src_pitch + (((src_left << 30) - src_left + src_right) * 4);
        uint32_t x_count = width;
        uint32_t y_count = height;
        do {
            do {
                uint32_t source_pixel = *(uint32_t *)(src - 4);
                if (source_pixel != key_color) {
                    uint32_t dest_pixel = *(uint32_t *)dst;
                    *(uint32_t *)dst = (source_pixel & dest_pixel) +
                                       (((source_pixel ^ dest_pixel) >> 1) & 0x7f7f7f);
                }
                src -= 4;
                dst += 4;
                x_count--;
            } while (x_count != 0);
            dst += dst_row_adjust;
            src += src_row_step;
            x_count = width;
            y_count--;
        } while (y_count != 0);
        return 0;
    }

    uint32_t y_step = *(uint32_t *)(self + 0xa8);
    uint32_t x_step = *(uint32_t *)(self + 0x98);
    uint32_t y_step_times_src_pitch = y_step * src_pitch;
    uint32_t neg_x_step_bytes = (0u - x_step) << 2;
    uint32_t x_error = *(uint32_t *)(self + 0x8c);
    uint32_t y_error = *(uint32_t *)(self + 0x9c);
    uint32_t x_add = *(uint32_t *)(self + 0x90);
    uint32_t y_add = *(uint32_t *)(self + 0xa0);
    uint32_t x_wrap = *(uint32_t *)(self + 0x94);
    uint32_t y_wrap = *(uint32_t *)(self + 0xa4);
    uint32_t key_color = *(uint32_t *)(source_obj + 0x50);
    uint32_t y_fraction = y_error;
    uint32_t y_count = height;

    do {
        uint32_t row_src = src;
        uint32_t x_fraction = x_error;
        uint32_t x_count = width;
        do {
            uint32_t source_pixel = *(uint32_t *)(src - 4);
            if (source_pixel != key_color) {
                uint32_t dest_pixel = *(uint32_t *)dst;
                *(uint32_t *)dst = (source_pixel & dest_pixel) +
                                   (((source_pixel ^ dest_pixel) >> 1) & 0x7f7f7f);
            }
            src += neg_x_step_bytes;
            dst += 4;
            uint32_t sum = x_fraction + x_add;
            uint32_t carry = (sum < x_fraction);
            x_fraction = sum;
            if (carry) {
                src -= 4;
                x_fraction -= x_wrap;
            }
            x_count--;
        } while (x_count != 0);

        src = row_src + y_step_times_src_pitch;
        dst += dst_row_adjust;
        uint32_t sum2 = y_fraction + y_add;
        uint32_t carry2 = (sum2 < y_fraction);
        y_fraction = sum2;
        if (carry2) {
            src += src_pitch;
            y_fraction -= y_wrap;
        }
        y_count--;
    } while (y_count != 0);

    return 0;
}
