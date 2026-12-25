#include "../types/canvas.h"

/* Averages two pixels per channel, folding the carry bytes back in so nothing saturates */
static uint32_t BlendPixel_49ac40(uint32_t src, uint32_t dst)
{
    uint32_t sum = ((src & dst) << 1) + ((src ^ dst) & 0x00fefefeu);
    uint32_t carry = (sum & 0x01010100u) >> 8;
    uint32_t fixup = (carry + 0x007f7f7fu) ^ 0x007f7f7fu;
    return ((src + dst) - fixup) | fixup;
}

/* Blits a rectangular region with colour-keyed per-pixel blending and two selectable scan modes */
GAME_FN(0x49ac40, THISCALL, uint32_t, Canvas_FlipAddKeyed, (Canvas *self, CanvasRef *src_ref, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    Canvas *surface = src_ref->canvas;
    if (CALL(Canvas_ClipFlipBlit, self, src_ref, arg2, arg3, arg4, arg5, arg6) != 0)
        return 0;

    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;
    uint32_t pitch = self->pitch;
    uint32_t row_delta = pitch - (width << 2);
    uint32_t stride = surface->pitch;
    uint32_t src_addr = self->src_top * stride + (self->src_right << 2) + (uint32_t)surface->pixels;
    uint32_t dst_addr = pitch * self->dst_top + (self->dst_left << 2) + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t key = surface->key_color;
        uint32_t src_left = self->src_left;
        uint32_t x_return = (src_left << 30) - src_left + self->src_right;
        uint32_t row_step = stride + (x_return << 2);
        uint32_t column = width;
        uint32_t row = height;

        do {
            do {
                uint32_t pixel = *(uint32_t *)(uintptr_t)(src_addr - 4);
                src_addr -= 4;
                if (pixel != key) {
                    uint32_t dst = *(uint32_t *)(uintptr_t)dst_addr;
                    *(uint32_t *)(uintptr_t)dst_addr = BlendPixel_49ac40(pixel, dst);
                }
                dst_addr += 4;
                column--;
            } while (column != 0);

            dst_addr += row_delta;
            src_addr += row_step;
            column = width;
            row--;
        } while (row != 0);
    } else {
        uint32_t key = surface->key_color;
        uint32_t inner_delta = (0u - (uint32_t)self->x_step) << 2;
        uint32_t outer_add = self->y_step * stride;
        uint32_t x_error = self->x_error;
        uint32_t y_acc = self->y_error;
        uint32_t x_add = self->x_add;
        uint32_t y_add = self->y_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_wrap = self->y_wrap;
        uint32_t column = width;
        uint32_t row = height;

        do {
            uint32_t row_base = src_addr;
            uint32_t x_acc = x_error;

            do {
                uint32_t pixel = *(uint32_t *)(uintptr_t)(src_addr - 4);
                if (pixel != key) {
                    uint32_t dst = *(uint32_t *)(uintptr_t)dst_addr;
                    *(uint32_t *)(uintptr_t)dst_addr = BlendPixel_49ac40(pixel, dst);
                }

                src_addr += inner_delta;
                dst_addr += 4;

                {
                    uint32_t prev = x_acc;
                    x_acc += x_add;
                    if (x_acc < prev) {
                        src_addr -= 4;
                        x_acc -= x_wrap;
                    }
                }
                column--;
            } while (column != 0);

            src_addr = row_base;
            dst_addr += row_delta;
            src_addr += outer_add;

            {
                uint32_t prev = y_acc;
                y_acc += y_add;
                if (y_acc < prev) {
                    src_addr += stride;
                    y_acc -= y_wrap;
                }
            }

            column = width;
            row--;
        } while (row != 0);
    }

    return 0;
}
