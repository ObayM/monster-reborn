#include "../types/canvas.h"

/* per pixel: dst - src, with the per channel borrows worked out in parallel */
static uint32_t BlendPixel_49b300(uint32_t src, uint32_t dst)
{
    uint32_t flip = ~dst;
    uint32_t generate = src & flip;
    uint32_t propagate = src ^ flip;

    generate <<= 1;
    propagate &= 0x00fefefe;
    generate += propagate;
    generate &= 0x01010100;
    generate >>= 8;
    generate += 0x007f7f7f;
    generate ^= 0x007f7f7f;

    return (dst | generate) - (src | generate);
}

/* byte addresses are kept as numbers, so they can step off the front of a row while sampling backwards */
static uint32_t Pixel_Load(const void *addr) { return *(const uint32_t *)addr; }
static void Pixel_Store(void *addr, uint32_t value) { *(uint32_t *)addr = value; }

/* blends a clipped source surface into the destination with stepped sampling */
GAME_FN(0x49b300, THISCALL, uint32_t, Canvas_FlipSub,
        (Canvas *self, CanvasRef *src_ref, uint32_t dst_x, uint32_t dst_y,
         int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    Canvas *src = src_ref->canvas;

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, dst_x, dst_y, src_rect, dst_size, clip) != 0) {
        return 0;
    }

    uint32_t dst_bottom = self->dst_bottom;
    uint32_t dst_left = self->dst_left;
    uint32_t dst_right = self->dst_right;
    uint32_t dst_top = self->dst_top;
    uint32_t dst_pitch = self->pitch;

    uint32_t row_count = dst_bottom - dst_top;
    uint32_t col_count = dst_right - dst_left;
    uint32_t dst_row_advance = dst_pitch - (col_count << 2);

    uint32_t src_pitch = src->pitch;
    uint32_t src_right = self->src_right;

    uint8_t *src_addr = (uint8_t *)src->pixels + self->src_top * src_pitch + (src_right << 2);
    uint8_t *dst_addr = (uint8_t *)self->pixels + dst_pitch * dst_top + (dst_left << 2);

    if (self->unscaled == 1) {
        uint32_t src_left = self->src_left;
        /* shifted by 30 here and by 2 below, so the src_left term wraps back to minus itself */
        uint32_t src_row_step = src_pitch + (((src_left << 30) - src_left + src_right) << 2);
        uint32_t rows = row_count;

        do {
            uint32_t cols = col_count;
            do {
                uint32_t src_word = Pixel_Load(src_addr - 4);
                src_addr -= 4;

                uint32_t dst_word = Pixel_Load(dst_addr);
                Pixel_Store(dst_addr, BlendPixel_49b300(src_word, dst_word));
                dst_addr += 4;
            } while (--cols != 0);

            dst_addr += dst_row_advance;
            src_addr += src_row_step;
        } while (--rows != 0);

        return 0;
    }

    uint32_t src_back_step = (0u - self->x_step) << 2;
    uint32_t row_src_step = self->y_step * src_pitch;

    uint32_t x_error_start = self->x_error;
    uint32_t y_error = self->y_error;
    uint32_t x_add = self->x_add;
    uint32_t x_wrap = self->x_wrap;
    uint32_t y_add = self->y_add;
    uint32_t y_wrap = self->y_wrap;

    uint32_t rows = row_count;

    do {
        uint32_t x_error = x_error_start;
        uint8_t *row_src_addr = src_addr;
        uint32_t cols = col_count;

        do {
            uint32_t src_word = Pixel_Load(src_addr - 4);
            uint32_t dst_word = Pixel_Load(dst_addr);
            Pixel_Store(dst_addr, BlendPixel_49b300(src_word, dst_word));

            src_addr += src_back_step;
            dst_addr += 4;

            uint32_t old_x_error = x_error;
            x_error += x_add;
            if (x_error < old_x_error) {
                src_addr -= 4;
                x_error -= x_wrap;
            }
        } while (--cols != 0);

        src_addr = row_src_addr + row_src_step;
        dst_addr += dst_row_advance;

        uint32_t old_y_error = y_error;
        y_error += y_add;
        if (y_error < old_y_error) {
            src_addr += src_pitch;
            y_error -= y_wrap;
        }
    } while (--rows != 0);

    return 0;
}
