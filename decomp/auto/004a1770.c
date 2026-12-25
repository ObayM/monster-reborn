#include "../types/canvas.h"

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
