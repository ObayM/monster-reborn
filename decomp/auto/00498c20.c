#include "../types/canvas.h"

/* turns a pixel address kept as a number into a readable pointer */
static inline uint32_t *Pixel(uint32_t addr) { return (uint32_t *)(uintptr_t)addr; }

/* blends a rectangle from a source surface into this one, averaging each colour channel;
 * the unscaled case is a straight loop, the other walks the precomputed stretch steps */
GAME_FN(0x498c20, THISCALL, uint32_t, Canvas_DrawHalf,
        (Canvas *self, CanvasRef *source, uint32_t dst_x, uint32_t dst_y,
         uint32_t src_rect, uint32_t dst_size, uint32_t clip_rect)) {
    Canvas *from = source->canvas;

    if (CALL(Canvas_ClipBlit, self, source, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0) {
        return 0;
    }

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t src_pitch = from->pitch;
    uint32_t src_left = self->src_left;
    uint32_t src_right = self->src_right;

    uint32_t src_row_adjust = src_pitch - (src_right << 2) + (src_left << 2);
    uint32_t dst_row_adjust = self->pitch - (width << 2);

    uint32_t src_start = self->src_top * src_pitch + (uint32_t)from->pixels + (src_left << 2);
    uint32_t dst_start = self->pitch * self->dst_top + (self->dst_left << 2) + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t cols = width;
        uint32_t rows = height;

        do {
            do {
                uint32_t src_pixel = *Pixel(src);
                uint32_t dst_pixel = *Pixel(dst);
                *Pixel(dst) = (src_pixel & dst_pixel) + (((src_pixel ^ dst_pixel) >> 1) & 0x7f7f7f);
                src += 4;
                dst += 4;
            } while (--cols != 0);

            dst += dst_row_adjust;
            src += src_row_adjust;
            cols = width;
        } while (--rows != 0);

        return 0;
    }

    uint32_t src_step = self->x_step << 2;
    uint32_t row_step = self->y_step * src_pitch;
    uint32_t x_err = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_err = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;

    uint32_t src_row = src_start;
    uint32_t dst = dst_start;
    uint32_t y_acc = y_err;
    uint32_t rows = height;

    do {
        uint32_t src = src_row;
        uint32_t x_acc = x_err;
        uint32_t cols = width;

        do {
            uint32_t src_pixel = *Pixel(src);
            uint32_t dst_pixel = *Pixel(dst);
            *Pixel(dst) = (src_pixel & dst_pixel) + (((src_pixel ^ dst_pixel) >> 1) & 0x7f7f7f);

            src += src_step;
            dst += 4;

            uint32_t next = x_acc + x_add;
            if (next < x_acc) {
                src += 4;
                next -= x_wrap;
            }
            x_acc = next;
        } while (--cols != 0);

        dst += dst_row_adjust;
        src_row += row_step;

        uint32_t ynext = y_acc + y_add;
        if (ynext < y_acc) {
            src_row += src_pitch;
            ynext -= y_wrap;
        }
        y_acc = ynext;
    } while (--rows != 0);

    return 0;
}
