#include "../types/canvas.h"

/* per-pixel average of two colors */
static uint32_t BlendAverage(uint32_t a, uint32_t b)
{
    return (a & b) + (((a ^ b) >> 1) & 0x7f7f7f);
}

/* blends the mirrored source at half strength into the destination rect, with fixed-point sub-pixel stepping */
GAME_FN(0x49a320, THISCALL, uint32_t, Canvas_FlipHalf,
        (Canvas *self, CanvasRef *source, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6))
{
    Canvas *src_canvas = source->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, source, p2, p3, p4, p5, p6) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_pitch = self->pitch;
    uint32_t src_pitch = src_canvas->pitch;
    uint8_t *dst = (uint8_t *)(dst_pitch * self->dst_top + 4 * self->dst_left + (uint32_t)self->pixels);
    uint8_t *src = (uint8_t *)(self->src_top * src_pitch + 4 * self->src_right + (uint32_t)src_canvas->pixels);
    uint32_t dst_row_step = dst_pitch - (width << 2);

    if (self->unscaled == 1) {
        /* the row is walked backwards, starting at its right end */
        uint32_t src_left = self->src_left;
        uint32_t src_row_step = src_pitch + 4 * ((src_left << 30) - src_left + self->src_right);
        uint32_t x = width;
        uint32_t y = height;

        do {
            do {
                uint32_t from_pix = *(uint32_t *)(src - 4);
                uint32_t to_pix = *(uint32_t *)dst;
                src -= 4;
                *(uint32_t *)dst = BlendAverage(from_pix, to_pix);
                dst += 4;
                x--;
            } while (x != 0);
            dst += dst_row_step;
            src += src_row_step;
            x = width;
            y--;
        } while (y != 0);
        return 0;
    }

    uint32_t x_step = self->x_step;
    uint32_t src_step = (0u - x_step) << 2;
    uint32_t src_row_step = self->y_step * src_pitch;
    uint32_t x_error = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_acc = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;
    uint32_t x = width;
    uint32_t y = height;

    do {
        uint8_t *row_src = src;
        uint32_t x_acc = x_error;

        do {
            uint32_t from_pix = *(uint32_t *)(src - 4);
            uint32_t to_pix = *(uint32_t *)dst;

            *(uint32_t *)dst = BlendAverage(from_pix, to_pix);
            src += src_step;
            dst += 4;

            uint32_t next = x_acc + x_add;
            if (next < x_acc) {
                src -= 4;
                next -= x_wrap;
            }
            x_acc = next;
            x--;
        } while (x != 0);

        src = row_src + src_row_step;
        dst += dst_row_step;
        x = width;

        uint32_t next_y = y_acc + y_add;
        if (next_y < y_acc) {
            src += src_pitch;
            next_y -= y_wrap;
        }
        y_acc = next_y;
        y--;
    } while (y != 0);
    return 0;
}
