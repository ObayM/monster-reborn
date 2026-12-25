#include "../types/canvas.h"

/* the average of two pixels */
static inline uint32_t HalfPixel(uint32_t src, uint32_t dst) {
    return (src & dst) + (((src ^ dst) >> 1) & 0x7f7f7f);
}

/* Blends the source half and half into this canvas mirrored left to right, skipping the key color. Always returns 0. */
GAME_FN(0x49a140, THISCALL, uint32_t, Canvas_FlipHalfKeyed,
        (Canvas *self, CanvasRef *source, int32_t x, int32_t y, int32_t *src_rect, int32_t *dst_size,
         int32_t *clip)) {
    Canvas *from = source->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, source, x, y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t pitch = self->pitch;
    uint32_t row_skip = pitch - width * 4;
    uint32_t src_pitch = from->pitch;
    uint32_t src = self->src_top * src_pitch + self->src_right * 4 + (uint32_t)from->pixels;
    uint32_t dst = pitch * self->dst_top + self->dst_left * 4 + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t key = from->key_color;
        uint32_t row_step = src_pitch + (self->src_right - self->src_left) * 4;
        uint32_t row = height;
        do {
            uint32_t column = width;
            do {
                uint32_t pixel = *(uint32_t *)(src - 4);
                if (pixel != key)
                    *(uint32_t *)dst = HalfPixel(pixel, *(uint32_t *)dst);
                src -= 4;
                dst += 4;
            } while (--column != 0);
            dst += row_skip;
            src += row_step;
        } while (--row != 0);
        return 0;
    }

    uint32_t y_step = self->y_step * src_pitch;
    uint32_t x_step = (0u - self->x_step) * 4;
    uint32_t x_error = self->x_error;
    uint32_t y_error = self->y_error;
    uint32_t x_add = self->x_add;
    uint32_t y_add = self->y_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_wrap = self->y_wrap;
    uint32_t key = from->key_color;
    uint32_t row = height;

    do {
        uint32_t row_start = src;
        uint32_t error = x_error;
        uint32_t column = width;
        do {
            uint32_t pixel = *(uint32_t *)(src - 4);
            if (pixel != key)
                *(uint32_t *)dst = HalfPixel(pixel, *(uint32_t *)dst);
            src += x_step;
            dst += 4;
            uint32_t before = error;
            error += x_add;
            if (error < before) {
                src -= 4;
                error -= x_wrap;
            }
        } while (--column != 0);

        src = row_start + y_step;
        dst += row_skip;
        uint32_t before = y_error;
        y_error += y_add;
        if (y_error < before) {
            src += src_pitch;
            y_error -= y_wrap;
        }
    } while (--row != 0);

    return 0;
}
