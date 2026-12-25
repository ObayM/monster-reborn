#include "../types/canvas.h"

/* blends one source pixel over the destination, each channel weighted by the source alpha */
static uint32_t BlendPixel(uint32_t src, uint32_t dst)
{
    uint32_t alpha = src & 0xff000000u;
    uint32_t spread = (alpha >> 24) + (alpha >> 16) + (alpha >> 8);

    uint32_t src_weight = spread & 0x00ff00ffu;
    if (src_weight == 0x00ff00ffu) {
        src_weight = 0x01000100u;
    }

    uint32_t dst_weight = ~spread & 0x00ff00ffu;
    if (dst_weight == 0x00ff00ffu) {
        dst_weight = 0x01000100u;
    }

    uint32_t weights = (dst_weight & 0x01ff0000u) | (src_weight & 0x1ffu);

    uint64_t product = (uint64_t)(((src >> 8) | (src << 24)) & 0xff0000ffu) * src_weight;
    uint32_t src_part = ((uint32_t)product & 0xff00u) | ((uint32_t)(product >> 32) >> 16);

    uint32_t green = ((src & 0x00ff0000u) >> 16) | ((dst & 0x00ff0000u) << 8);
    product = (uint64_t)green * weights;
    uint32_t green_carry = (uint32_t)(product >> 32) & 0xff0000u;
    uint32_t mid_part = ((uint32_t)product & 0xff00u) << 8;

    uint32_t src_mixed = mid_part | src_part;

    product = (uint64_t)(((dst >> 8) | (dst << 24)) & 0xff0000ffu) * dst_weight;
    uint32_t dst_mixed = ((uint32_t)product & 0xff00u)
                       | ((uint32_t)(product >> 32) >> 16)
                       | green_carry;

    uint32_t carry = (((src_mixed & dst_mixed) << 1) + ((src_mixed ^ dst_mixed) & 0x00fefefeu))
                   & 0x01010100u;
    carry = ((carry >> 8) + 0x7f7f7fu) ^ 0x7f7f7fu;
    return ((src_mixed + dst_mixed) - carry) | carry;
}

/* blends a possibly scaled source pixel block into the destination surface */
GAME_FN(0x4a0ee0, THISCALL, uint32_t, Canvas_DrawAlpha,
        (Canvas *self, CanvasRef *ref, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    Canvas *image = ref->canvas;

    if (CALL(Canvas_ClipBlit, self, ref, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t stride = image->pitch;
    uint32_t width = self->dst_right - self->dst_left;
    uint32_t height = self->dst_bottom - self->dst_top;

    uint32_t src_row_skip = stride - (self->src_right << 2) + (self->src_left << 2);
    uint32_t dst_row_skip = self->pitch - (width << 2);

    uint8_t *src = (uint8_t *)image->pixels + self->src_top * stride + (self->src_left << 2);
    uint8_t *dst = (uint8_t *)self->pixels + self->pitch * self->dst_top + (self->dst_left << 2);

    if (self->unscaled == 1) {
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t pixel = *(uint32_t *)src;
                src += 4;
                *(uint32_t *)dst = BlendPixel(pixel, *(uint32_t *)dst);
                dst += 4;
            } while (--cols != 0);

            dst += dst_row_skip;
            src += src_row_skip;
        } while (--rows != 0);
    } else {
        uint32_t x_err = self->x_error;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t x_step = self->x_step << 2;
        uint32_t y_err = self->y_error;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;
        uint32_t y_row = self->y_step * stride;

        uint32_t rows = height;
        do {
            uint8_t *row_src = src;
            uint32_t x_run = x_err;
            uint32_t cols = width;

            do {
                uint32_t pixel = *(uint32_t *)src;
                src += x_step;
                *(uint32_t *)dst = BlendPixel(pixel, *(uint32_t *)dst);
                dst += 4;

                uint32_t next = x_run + x_add;
                if (next < x_run) {
                    src += 4;
                    next -= x_wrap;
                }
                x_run = next;
            } while (--cols != 0);

            src = row_src;
            dst += dst_row_skip;
            src += y_row;

            uint32_t next = y_err + y_add;
            if (next < y_err) {
                src += stride;
                next -= y_wrap;
            }
            y_err = next;
        } while (--rows != 0);
    }

    return 0;
}
