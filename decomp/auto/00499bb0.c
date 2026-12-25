#include "../types/canvas.h"

/* the per-pixel step of the blitter: a rounded (dst - src) blend of two 32-bit pixels */
static uint32_t BlendPixels(uint32_t src_pixel, uint32_t dst_pixel)
{
    uint32_t m = ((src_pixel & ~dst_pixel) << 1) + ((src_pixel ^ ~dst_pixel) & 0x00fefefe);
    m = (m & 0x01010100) >> 8;
    m = (m + 0x007f7f7f) ^ 0x007f7f7f;
    return (dst_pixel | m) - (src_pixel | m);
}

/* blends a scaled rectangular surface region into the destination buffer */
GAME_FN(0x499bb0, THISCALL, uint32_t, Canvas_DrawSub,
        (Canvas *self, CanvasRef *source_ref, uint32_t dst_x, uint32_t dst_y,
         uint32_t src_rect, uint32_t dst_size, uint32_t clip_rect))
{
    Canvas *source = source_ref->canvas;
    if (CALL(Canvas_ClipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip_rect) != 0)
        return 0;

    uint32_t source_pitch = source->pitch;
    uint32_t dst_left = self->dst_left;
    uint32_t dst_right = self->dst_right;
    uint32_t dst_top = self->dst_top;
    uint32_t dst_bottom = self->dst_bottom;
    uint32_t width = dst_right - dst_left;
    uint32_t height = dst_bottom - dst_top;

    uint32_t src_left = self->src_left;
    uint32_t src_right = self->src_right;
    uint32_t src_top = self->src_top;
    uint32_t dest_pitch = self->pitch;

    uint32_t src_stride = source_pitch - (src_right << 2) + (src_left << 2);
    uint32_t dest_stride = dest_pitch - (width << 2);
    uint32_t src = src_top * source_pitch + (uint32_t)source->pixels + (src_left << 2);
    uint32_t dst = dest_pitch * dst_top + (dst_left << 2) + (uint32_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t x = width;
        uint32_t y = height;
        do {
            do {
                uint32_t source_pixel = *(uint32_t *)src;
                uint32_t dest_pixel = *(uint32_t *)dst;
                src += 4;
                *(uint32_t *)dst = BlendPixels(source_pixel, dest_pixel);
                dst += 4;
            } while (--x != 0);
            dst += dest_stride;
            src += src_stride;
            x = width;
        } while (--y != 0);
        return 0;
    }

    uint32_t x_error = self->x_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t x_step = self->x_step;
    uint32_t y_error = self->y_error;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;
    uint32_t y_step = self->y_step;
    uint32_t inner_step = x_step << 2;
    uint32_t row_step = y_step * source_pitch;
    uint32_t row_error = y_error;
    uint32_t x = width;
    uint32_t y = height;

    do {
        uint32_t row_start = src;
        uint32_t col_error = x_error;
        uint32_t previous;
        do {
            uint32_t source_pixel = *(uint32_t *)src;
            uint32_t dest_pixel = *(uint32_t *)dst;
            *(uint32_t *)dst = BlendPixels(source_pixel, dest_pixel);
            src += inner_step;
            dst += 4;
            previous = col_error;
            col_error += x_add;
            if (col_error < previous) {
                src += 4;
                col_error -= x_wrap;
            }
        } while (--x != 0);
        src = row_start + row_step;
        dst += dest_stride;
        x = width;
        previous = row_error;
        row_error += y_add;
        if (row_error < previous) {
            src += source_pitch;
            row_error -= y_wrap;
        }
    } while (--y != 0);
    return 0;
}
