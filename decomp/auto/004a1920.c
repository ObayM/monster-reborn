#include "../types/canvas.h"

static uint32_t Sub4a1920_Load32(uint32_t addr) {
    return *(const uint32_t *)(uintptr_t)addr;
}
static void Sub4a1920_Store32(uint32_t addr, uint32_t val) {
    *(uint32_t *)(uintptr_t)addr = val;
}

/* copies the source pixels right to left, clearing the top byte of each one */
GAME_FN(0x4a1920, THISCALL, uint32_t, Canvas_FlipRgb, (Canvas *self, CanvasRef *source_ref, int32_t dst_x, int32_t dst_y, int32_t *src_rect, int32_t *dst_size, int32_t *clip)) {
    Canvas *source = source_ref->canvas;
    uint32_t result = CALL(Canvas_ClipFlipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip);
    if (result != 0) {
        return 0;
    }

    uint32_t rows = self->dst_bottom - self->dst_top;
    uint32_t cols = self->dst_right - self->dst_left;
    uint32_t pitch = self->pitch;
    uint32_t dst_row_padding = pitch - (cols << 2);
    uint32_t source_pitch = source->pitch;
    uint32_t src_right = self->src_right;
    uint32_t src_start = self->src_top * source_pitch + src_right * 4 + (uint32_t)(uintptr_t)source->pixels;
    uint32_t dst_start = pitch * self->dst_top + self->dst_left * 4 + (uint32_t)(uintptr_t)self->pixels;

    if (self->unscaled == 1) {
        uint32_t src_left = self->src_left;
        uint32_t src_span = ((src_left << 30) - src_left) + src_right;
        uint32_t src_row_advance = source_pitch + (src_span << 2);
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t rows_left = rows;
        do {
            uint32_t cols_left = cols;
            do {
                uint32_t pixel = Sub4a1920_Load32(src - 4);
                src -= 4;
                Sub4a1920_Store32(dst, pixel & 0xffffff);
                dst += 4;
                cols_left--;
            } while (cols_left != 0);
            dst += dst_row_padding;
            src += src_row_advance;
            rows_left--;
        } while (rows_left != 0);
    } else {
        uint32_t x_step = self->x_step;
        uint32_t src_back = (0u - x_step) << 2;
        uint32_t src_row_advance = self->y_step * source_pitch;
        uint32_t x_add = self->x_add;
        uint32_t x_wrap = self->x_wrap;
        uint32_t x_error = self->x_error;
        uint32_t y_add = self->y_add;
        uint32_t y_wrap = self->y_wrap;
        uint32_t dst = dst_start;
        uint32_t y_acc = self->y_error;
        uint32_t src_row_base = src_start;
        uint32_t rows_left = rows;
        do {
            uint32_t src = src_row_base;
            uint32_t x_acc = x_error;
            uint32_t cols_left = cols;
            do {
                uint32_t pixel = Sub4a1920_Load32(src - 4);
                src += src_back;
                pixel &= 0xffffff;
                Sub4a1920_Store32(dst, pixel);
                dst += 4;
                uint32_t x_sum = x_acc + x_add;
                uint32_t x_carry = (x_sum < x_acc);
                x_acc = x_sum;
                if (x_carry) {
                    src -= 4;
                    x_acc -= x_wrap;
                }
                cols_left--;
            } while (cols_left != 0);
            dst += dst_row_padding;
            uint32_t next_row_base = src_row_base + src_row_advance;
            uint32_t y_sum = y_acc + y_add;
            uint32_t y_carry = (y_sum < y_acc);
            y_acc = y_sum;
            if (y_carry) {
                next_row_base += source_pitch;
                y_acc -= y_wrap;
            }
            src_row_base = next_row_base;
            rows_left--;
        } while (rows_left != 0);
    }
    return 0;
}
