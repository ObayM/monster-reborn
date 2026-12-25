#include "../types/canvas.h"

static uint32_t Sub4a1920_Load32(uint32_t addr) {
    return *(const uint32_t *)(uintptr_t)addr;
}
static void Sub4a1920_Store32(uint32_t addr, uint32_t val) {
    *(uint32_t *)(uintptr_t)addr = val;
}

/* copies the source pixels right to left, clearing the top byte of each one */
GAME_FN(0x4a1920, THISCALL, uint32_t, Canvas_FlipRgb, (Canvas *self, CanvasRef *source_ref, int32_t dst_x, int32_t dst_y, int32_t *src_rect, int32_t *dst_size, int32_t *clip)) {
    uint32_t source_addr = FIELD(uint32_t, source_ref, 0x8);
    uint32_t result = CALL(Canvas_ClipFlipBlit, self, source_ref, dst_x, dst_y, src_rect, dst_size, clip);
    if (result != 0) {
        return 0;
    }

    uint32_t rows = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    uint32_t cols = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    uint32_t dst_row_padding = FIELD(uint32_t, self, 0x28) - (cols << 2);
    uint32_t source_pitch = Sub4a1920_Load32(source_addr + 0x28);
    uint32_t src_right = FIELD(uint32_t, self, 0x70);
    uint32_t src_start = FIELD(uint32_t, self, 0x6c) * source_pitch + src_right * 4
                       + Sub4a1920_Load32(source_addr + 0x8);
    uint32_t dst_start = FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c)
                       + FIELD(uint32_t, self, 0x78) * 4 + FIELD(uint32_t, self, 0x8);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t src_left = FIELD(uint32_t, self, 0x68);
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
        uint32_t src_back = (0u - FIELD(uint32_t, self, 0x98)) << 2;
        uint32_t src_row_advance = FIELD(uint32_t, self, 0xa8) * source_pitch;
        uint32_t x_add = FIELD(uint32_t, self, 0x90);
        uint32_t x_wrap = FIELD(uint32_t, self, 0x94);
        uint32_t x_error = FIELD(uint32_t, self, 0x8c);
        uint32_t y_add = FIELD(uint32_t, self, 0xa0);
        uint32_t y_wrap = FIELD(uint32_t, self, 0xa4);
        uint32_t dst = dst_start;
        uint32_t y_acc = FIELD(uint32_t, self, 0x9c);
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
