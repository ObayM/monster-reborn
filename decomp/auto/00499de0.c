#include "../types/canvas.h"

/* draws a mirrored region of the source canvas into this one, skipping pixels equal to the key color */
GAME_FN(0x499de0, THISCALL, uint32_t, Canvas_FlipKeyed,
        (Canvas *self, CanvasRef *source, int32_t arg2, int32_t arg3,
         int32_t *arg4, int32_t *arg5, int32_t *arg6))
{
    Canvas *src = source->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, source, arg2, arg3, arg4, arg5, arg6) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t dst_stride = self->pitch - width * 4;
    uint32_t src_pitch = src->pitch;
    uint8_t *src_pos = (uint8_t *)src->pixels + self->src_top * src_pitch + self->src_right * 4;
    uint8_t *dst_pos = (uint8_t *)self->pixels + self->pitch * self->dst_top + self->dst_left * 4;
    uint32_t key = src->key_color;

    if (self->unscaled == 1) {
        uint32_t left = self->src_left;
        uint32_t src_step = src_pitch + (((left << 30) - left + self->src_right) << 2);

        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                src_pos -= 4;
                uint32_t pixel = *(uint32_t *)src_pos;
                if (pixel != key)
                    *(uint32_t *)dst_pos = pixel;
                dst_pos += 4;
            } while (--cols != 0);
            dst_pos += dst_stride;
            src_pos += src_step;
        } while (--rows != 0);
        return 0;
    }

    uint32_t src_x_step = (uint32_t)-self->x_step << 2;
    uint32_t src_row_step = self->y_step * src_pitch;
    uint32_t x_error = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_error = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;

    uint32_t rows = height;
    do {
        uint32_t cols = width;
        uint8_t *pos = src_pos;
        uint32_t x = x_error;

        do {
            uint32_t pixel = *(uint32_t *)(pos - 4);
            pos += src_x_step;
            if (pixel != key)
                *(uint32_t *)dst_pos = pixel;
            dst_pos += 4;
            uint32_t x_next = x + x_add;
            if (x_next < x) {
                pos -= 4;
                x_next -= x_wrap;
            }
            x = x_next;
        } while (--cols != 0);

        dst_pos += dst_stride;
        src_pos += src_row_step;
        uint32_t y_next = y_error + y_add;
        if (y_next < y_error) {
            src_pos += src_pitch;
            y_next -= y_wrap;
        }
        y_error = y_next;
    } while (--rows != 0);
    return 0;
}
