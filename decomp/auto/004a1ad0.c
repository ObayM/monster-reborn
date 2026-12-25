#include "../types/canvas.h"
#include "../pixels.h"

/* blends one pixel: every channel becomes src*alpha/256 + dst*(255-alpha)/256, capped at 255 */
static uint32_t BlendPixel_4a1ad0(uint32_t src, uint32_t dst)
{
    uint32_t alpha = src & 0xff000000u;
    uint32_t alpha2 = alpha;
    uint32_t alpha3 = alpha;

    alpha >>= 24;
    alpha2 >>= 16;
    alpha3 >>= 8;
    alpha = alpha + alpha2 + alpha3;

    /* each channel's weight, 255 clamped up to 256 so a full channel survives the >> 8 */
    uint32_t src_weight = alpha & 0x00ff00ffu;
    if (src_weight == 0x00ff00ffu)
        src_weight = 0x01000100u;

    uint32_t dst_weight = ~alpha & 0x00ff00ffu;
    if (dst_weight == 0x00ff00ffu)
        dst_weight = 0x01000100u;

    uint32_t mix = (dst_weight & 0x01ff0000u) | (src_weight & 0x000001ffu);

    /* channel bytes parked far apart, so the partial products never overlap */
    uint32_t src_rot8 = (src >> 8) | (src << 24);
    uint32_t red_pair = ((src & 0x00ff0000u) >> 16) | ((dst & 0x00ff0000u) << 8);

    uint64_t prod1 = (uint64_t)(src_rot8 & 0xff0000ffu) * src_weight;
    uint32_t low1 = (uint32_t)prod1 & 0x0000ff00u;
    uint32_t high1 = (uint32_t)(prod1 >> 32);
    high1 >>= 16;
    uint32_t weighted1 = low1 | high1;

    uint64_t prod2 = (uint64_t)red_pair * mix;
    uint32_t low2 = ((uint32_t)prod2 & 0x0000ff00u) << 8;
    uint32_t high2 = (uint32_t)(prod2 >> 32) & 0x00ff0000u;
    uint32_t left = low2 | weighted1;

    uint32_t dst_rot8 = (dst >> 8) | (dst << 24);
    uint32_t dst_part = dst_rot8 & 0xff0000ffu;

    uint64_t prod3 = (uint64_t)dst_part * dst_weight;
    uint32_t low3 = (uint32_t)prod3 & 0x0000ff00u;
    uint32_t high3 = (uint32_t)(prod3 >> 32);
    high3 >>= 16;
    uint32_t right = low3 | high3 | high2;

    /* per byte, left + right with 0xff where the byte overflowed */
    uint32_t carry = (right & left) << 1;
    carry += (right ^ left) & 0xfefefeu;
    carry &= 0x01010100u;
    carry >>= 8;
    carry += 0x7f7f7fu;
    carry ^= 0x7f7f7fu;

    uint32_t out = (left + right) - carry;
    out |= carry;
    return out;
}

/* alpha-blends a horizontally mirrored rectangle of one canvas into another */
GAME_FN(0x4a1ad0, THISCALL, uint32_t, Canvas_FlipAlpha,
        (Canvas *self, CanvasRef *src_ref, int32_t dst_x, int32_t dst_y,
         int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *src = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0)
        return 0;

    uint32_t rows = self->dst_bottom - self->dst_top;
    uint32_t columns = self->dst_right - self->dst_left;
    uint32_t stride = self->pitch;
    uint32_t dst_row = self->dst_top;
    uint32_t dst_column = self->dst_left;
    uint32_t dst_row_adj = stride - (columns << 2);
    uint32_t src_column = self->src_right;
    uint32_t src_pitch = src->pitch;
    uint32_t src_row = self->src_top;

    uint32_t src_base = (src_row * src_pitch) + (src_column << 2) + (uint32_t)src->pixels;
    uint32_t dst_base = (stride * dst_row) + (dst_column << 2) + (uint32_t)self->pixels;

    uint8_t mode = self->unscaled;
    uint32_t src_addr;
    uint32_t dst_addr;

    if (mode == 1) {
        uint32_t src_left = self->src_left;
        uint32_t span = (src_left << 30) - src_left + src_column;
        uint32_t src_row_adj = src_pitch + (span << 2);

        src_addr = src_base;
        dst_addr = dst_base;
        uint32_t outer = rows;
        do {
            uint32_t inner = columns;
            do {
                src_addr -= 4;
                uint32_t src_pixel = *(uint32_t *)src_addr;
                uint32_t dst_pixel = *(uint32_t *)dst_addr;
                *(uint32_t *)dst_addr = BlendPixel_4a1ad0(src_pixel, dst_pixel);
                dst_addr += 4;
            } while (--inner != 0);

            dst_addr += dst_row_adj;
            src_addr += src_row_adj;
        } while (--outer != 0);
    } else {
        uint32_t src_step = (0u - self->x_step) << 2;
        uint32_t src_row_adj = self->y_step * src_pitch;
        uint32_t x_error_start = self->x_error;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t y_error = self->y_error;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;

        src_addr = src_base;
        dst_addr = dst_base;
        uint32_t outer = rows;
        do {
            uint32_t row_start = src_addr;
            uint32_t x_error = x_error_start;
            uint32_t inner = columns;
            do {
                uint32_t src_pixel = *(uint32_t *)(src_addr - 4);
                src_addr += src_step;

                uint32_t dst_pixel = *(uint32_t *)dst_addr;
                *(uint32_t *)dst_addr = BlendPixel_4a1ad0(src_pixel, dst_pixel);
                dst_addr += 4;

                uint32_t old_x_error = x_error;
                x_error += x_add;
                if (x_error < old_x_error) {
                    src_addr -= 4;
                    x_error -= x_wrap;
                }
            } while (--inner != 0);

            src_addr = row_start;
            dst_addr += dst_row_adj;
            src_addr += src_row_adj;

            uint32_t old_y_error = y_error;
            y_error += y_add;
            if (y_error < old_y_error) {
                src_addr += src_pitch;
                y_error -= y_wrap;
            }
        } while (--outer != 0);
    }

    return 0;
}
