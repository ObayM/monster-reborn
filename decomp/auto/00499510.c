#include "../types/canvas.h"

/* adds two pixels, each byte clamped at 0xff */
static uint32_t BlendPixel_Add(uint32_t src, uint32_t dst) {
    uint32_t carry = ((((src & dst) << 1) + ((src ^ dst) & 0xfefefe)) & 0x1010100) >> 8;
    carry = (carry + 0x7f7f7f) ^ 0x7f7f7f;
    return ((src + dst) - carry) | carry;
}

/* draws a scaled, color-keyed/blended rectangle between two surfaces and returns 0 */
GAME_FN(0x499510, THISCALL, uint32_t, Canvas_DrawAddKeyed,
        (Canvas *self, CanvasRef *arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    Canvas *source = ((CanvasRef *)arg1)->canvas;

    if (CALL(Canvas_ClipBlit, self, arg1, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t src_pitch = source->pitch;
    uint32_t src_left_bytes = self->src_left * 4;
    uint32_t src_row_skip = src_pitch - self->src_right * 4 + src_left_bytes;
    uint32_t dst_row_skip = self->pitch - width * 4;

    uint8_t *src_pos = (uint8_t *)source->pixels + self->src_top * src_pitch + src_left_bytes;
    uint8_t *dst_pos = (uint8_t *)self->pixels + self->pitch * self->dst_top + self->dst_left * 4;
    uint32_t key = source->key_color;

    if (self->unscaled == 1) {
        uint32_t column = width;
        uint32_t row = height;

        do {
            do {
                uint32_t src = *(uint32_t *)src_pos;
                src_pos += 4;
                if (src != key) {
                    *(uint32_t *)dst_pos = BlendPixel_Add(src, *(uint32_t *)dst_pos);
                }
                dst_pos += 4;
            } while (--column != 0);

            dst_pos += dst_row_skip;
            src_pos += src_row_skip;
            column = width;
        } while (--row != 0);

        return 0;
    }

    uint32_t src_step = self->x_step * 4;
    uint32_t row_skip = self->y_step * src_pitch;
    uint32_t x_init = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_acc = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;
    uint32_t column = width;
    uint32_t row = height;

    do {
        uint8_t *row_src = src_pos;
        uint32_t x_acc = x_init;

        do {
            uint32_t src = *(uint32_t *)src_pos;
            if (src != key) {
                *(uint32_t *)dst_pos = BlendPixel_Add(src, *(uint32_t *)dst_pos);
            }

            src_pos += src_step;
            dst_pos += 4;

            uint32_t next = x_acc + x_add;
            if (next < x_acc) {
                src_pos += 4;
                next -= x_wrap;
            }
            x_acc = next;
        } while (--column != 0);

        src_pos = row_src;
        dst_pos += dst_row_skip;
        src_pos += row_skip;
        column = width;

        uint32_t next = y_acc + y_add;
        if (next < y_acc) {
            src_pos += src_pitch;
            next -= y_wrap;
        }
        y_acc = next;
    } while (--row != 0);

    return 0;
}
