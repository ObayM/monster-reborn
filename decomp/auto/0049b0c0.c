#include "../types/canvas.h"

/* takes the source's channels away from the destination's, stopping at zero */
static inline uint32_t SubPixel(uint32_t src, uint32_t dst) {
    uint32_t not_dst = ~dst;
    uint32_t sum = ((src & not_dst) << 1) + ((src ^ not_dst) & 0xfefefe);
    uint32_t carry = (sum & 0x01010100) >> 8;
    uint32_t full = (carry + 0x7f7f7f) ^ 0x7f7f7f;
    return (dst | full) - (src | full);
}

/* draws the source flipped left to right onto this canvas, subtracting every pixel the color key leaves */
GAME_FN(0x49b0c0, THISCALL, uint32_t, Canvas_FlipSubKeyed,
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
                src -= 4;
                uint32_t pixel = *(uint32_t *)src;
                if (pixel != key)
                    *(uint32_t *)dst = SubPixel(pixel, *(uint32_t *)dst);
                dst += 4;
            } while (--column != 0);
            dst += row_skip;
            src += row_step;
        } while (--row != 0);
        return 0;
    }

    uint32_t x_step = (0u - self->x_step) * 4;
    uint32_t x_error = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_error = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;
    uint32_t y_step = self->y_step * src_pitch;
    uint32_t key = from->key_color;
    uint32_t row = height;

    do {
        uint32_t error = x_error;
        uint32_t row_start = src;
        uint32_t column = width;
        do {
            uint32_t pixel = *(uint32_t *)(src - 4);
            if (pixel != key)
                *(uint32_t *)dst = SubPixel(pixel, *(uint32_t *)dst);
            src += x_step;
            dst += 4;
            uint32_t before = error;
            error += x_add;
            if (error < before) {
                src -= 4;
                error -= x_wrap;
            }
        } while (--column != 0);
        dst += row_skip;

        uint32_t before = y_error;
        src = row_start + y_step;
        y_error += y_add;
        if (y_error < before) {
            src += src_pitch;
            y_error -= y_wrap;
        }
    } while (--row != 0);

    return 0;
}
