#include "../types/canvas.h"

/* blends a source scanline buffer onto a destination buffer at half intensity, skipping the key
   color, either straight across the rows or along the fractional stretch steps */
GAME_FN(0x498a40, THISCALL, uint32_t, Canvas_DrawHalfKeyed,
        (Canvas *self, CanvasRef *src_ref, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6))
{
    Canvas *source = src_ref->canvas;
    if (CALL(Canvas_ClipBlit, self, src_ref, a2, a3, a4, a5, a6) != 0) {
        return 0;
    }

    uint32_t src_pitch = source->pitch;
    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_row_gap = self->pitch - width * 4;
    uint32_t src_row_gap = src_pitch - (self->src_right - self->src_left) * 4;
    uint8_t *src = (uint8_t *)source->pixels + self->src_top * src_pitch + self->src_left * 4;
    uint8_t *dst = (uint8_t *)self->pixels + self->dst_top * self->pitch + self->dst_left * 4;
    uint32_t key = source->key_color;
    uint8_t unscaled = self->unscaled;

    if (unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t v = *(uint32_t *)src;
                src += 4;
                if (v != key) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = (v & d) + (((v ^ d) >> 1) & 0x7f7f7f);
                }
                dst += 4;
            } while (--cols);
            dst += dst_row_gap;
            src += src_row_gap;
        } while (--rows);
        return 0;
    }

    uint32_t x_step = self->x_step * 4;
    uint32_t y_step = self->y_step * src_pitch;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;
    uint32_t x_err = self->x_error;
    uint32_t y_err = self->y_error;
    uint32_t rows = height;
    do {
        uint8_t *row_src = src;
        uint32_t row_x_err = x_err;
        uint32_t cols = width;
        do {
            uint32_t v = *(uint32_t *)src;
            if (v != key) {
                uint32_t d = *(uint32_t *)dst;
                *(uint32_t *)dst = (d & v) + (((v ^ d) >> 1) & 0x7f7f7f);
            }
            src += x_step;
            dst += 4;
            uint32_t prev = row_x_err;
            row_x_err += x_add;
            if (row_x_err < prev) {
                src += 4;
                row_x_err -= x_wrap;
            }
        } while (--cols);
        src = row_src;
        dst += dst_row_gap;
        src += y_step;
        uint32_t prev_y = y_err;
        y_err += y_add;
        if (y_err < prev_y) {
            src += src_pitch;
            y_err -= y_wrap;
        }
    } while (--rows);

    return 0;
}
