#include "../types/canvas.h"

/* copies a transformed rectangular region from a source surface into this surface, reading it back to front */
GAME_FN(0x499f90, THISCALL, uint32_t, Canvas_Flip, (Canvas *self, CanvasRef *source_ref,
    int32_t dst_x, int32_t dst_y, int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *source = source_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0) {
        return 0;
    }

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_row_skip = self->pitch - width * 4;
    uint32_t dst = (uint32_t)(uintptr_t)self->pixels + self->pitch * self->dst_top + self->dst_left * 4;

    uint32_t source_pitch = source->pitch;
    uint32_t src = (uint32_t)(uintptr_t)source->pixels + self->src_top * source_pitch + self->src_right * 4;

    if (self->unscaled == 1) {
        uint32_t src_row_skip = source_pitch + (self->src_right - self->src_left) * 4;

        uint32_t rows_left = height;
        do {
            uint32_t columns_left = width;
            do {
                uint32_t pixel = *(uint32_t *)(src - 4);
                src -= 4;
                *(uint32_t *)dst = pixel;
                dst += 4;
                columns_left--;
            } while (columns_left != 0);

            dst += dst_row_skip;
            src += src_row_skip;
            rows_left--;
        } while (rows_left != 0);
    } else {
        uint32_t src_pixel_step = (0u - self->x_step) << 2;
        uint32_t src_row_step = self->y_step * source_pitch;
        uint32_t x_acc_start = self->x_error;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_acc = self->y_error;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;

        uint32_t rows_left = height;
        do {
            uint32_t row_src = src;
            uint32_t x_acc = x_acc_start;
            uint32_t columns_left = width;

            do {
                uint32_t pixel = *(uint32_t *)(src - 4);
                src += src_pixel_step;
                *(uint32_t *)dst = pixel;
                dst += 4;

                uint32_t x_next = x_acc + x_add;
                if (x_next < x_acc) {
                    src += 0xfffffffcu;
                    x_next -= x_wrap;
                }
                x_acc = x_next;
                columns_left--;
            } while (columns_left != 0);

            src = row_src;
            dst += dst_row_skip;
            src += src_row_step;

            uint32_t y_next = y_acc + y_add;
            if (y_next < y_acc) {
                src += source_pitch;
                y_next -= y_wrap;
            }
            y_acc = y_next;
            rows_left--;
        } while (rows_left != 0);
    }

    return 0;
}
