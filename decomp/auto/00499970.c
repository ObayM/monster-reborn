#include "../types/canvas.h"

/* Blends one source pixel over a destination pixel, per 8-bit channel. */
static uint32_t BlendPixel(uint32_t src, uint32_t dst)
{
    uint32_t flip = ~dst;
    uint32_t up = (src & flip) << 1;
    uint32_t carry = (src ^ flip) & 0xfefefeu;
    up = (up + carry) & 0x01010100u;
    up = (up >> 8) + 0x7f7f7fu;
    up ^= 0x7f7f7fu;
    return (dst | up) - (src | up);
}

/* Draws the clipped part of a source canvas onto this one, scaling it if needed and skipping the key color. */
GAME_FN(0x499970, THISCALL, uint32_t, Canvas_DrawSubKeyed,
        (Canvas *self, CanvasRef *source, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    Canvas *source_canvas = source->canvas;
    if (CALL(Canvas_ClipBlit, self, source, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t src_pitch = source_canvas->pitch;

    uint32_t src_left4 = self->src_left << 2;
    uint32_t src_right4 = self->src_right << 2;
    uint32_t src_row_step = src_pitch - src_right4 + src_left4;

    uint32_t dst_pitch = self->pitch;
    uint32_t dst_row_step = dst_pitch - (width << 2);

    uint8_t *src = (uint8_t *)(self->src_top * src_pitch + (uint32_t)source_canvas->pixels + src_left4);
    uint8_t *dst = (uint8_t *)(dst_pitch * self->dst_top + self->dst_left * 4 + (uint32_t)self->pixels);

    if (self->unscaled == 1) {
        uint32_t transparent = source_canvas->key_color;
        uint32_t x = width;
        uint32_t y = height;

        do {
            do {
                uint32_t s = *(uint32_t *)src;
                src += 4;
                if (s != transparent) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = BlendPixel(s, d);
                }
                dst += 4;
                x--;
            } while (x != 0);

            dst += dst_row_step;
            src += src_row_step;
            x = width;
            y--;
        } while (y != 0);

        return 0;
    } else {
        uint32_t y_row_step = self->y_step * src_pitch;
        uint32_t x_step = self->x_step << 2;
        uint32_t transparent = source_canvas->key_color;
        uint32_t x_error = self->x_error;
        uint32_t y_error = self->y_error;
        uint32_t x_add = self->x_add;
        uint32_t y_add = self->y_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_wrap = self->y_wrap;
        uint8_t *row_src = src;
        uint32_t y = height;

        do {
            uint32_t x = width;
            uint32_t xe = x_error;

            do {
                uint32_t s = *(uint32_t *)src;
                if (s != transparent) {
                    uint32_t d = *(uint32_t *)dst;
                    *(uint32_t *)dst = BlendPixel(s, d);
                }

                src += x_step;
                dst += 4;

                uint32_t next = xe + x_add;
                uint32_t wrapped = next < xe;
                xe = next;
                if (wrapped) {
                    src += 4;
                    xe -= x_wrap;
                }

                x--;
            } while (x != 0);

            src = row_src;
            dst += dst_row_step;
            src += y_row_step;

            uint32_t next = y_error + y_add;
            uint32_t wrapped = next < y_error;
            y_error = next;
            if (wrapped) {
                src += src_pitch;
                y_error -= y_wrap;
            }

            row_src = src;
            y--;
        } while (y != 0);

        return 0;
    }
}
