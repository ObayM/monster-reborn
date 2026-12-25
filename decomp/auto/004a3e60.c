#include "../decomp.h"

static uint32_t read32(uint32_t addr) { return *(uint32_t *)addr; }
static void write32(uint32_t addr, uint32_t val) { *(uint32_t *)addr = val; }
static unsigned char read8(uint32_t addr) { return *(unsigned char *)addr; }

/* blits the source rectangle mirrored left to right, keeping the destination pixel's alpha byte; returns 0 */
GAME_FN(0x4a3e60, THISCALL, uint32_t, Canvas_FlipKeepAlpha, (void *self, void *src_ref, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    uint32_t self_addr = (uint32_t)self;
    uint32_t src_ref_addr = (uint32_t)src_ref;
    uint32_t source = read32(src_ref_addr + 8);

    if (CALL(Canvas_ClipFlipBlit, self, src_ref, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t dst_bottom = read32(self_addr + 0x84);
    uint32_t dst_left = read32(self_addr + 0x78);
    uint32_t dst_right = read32(self_addr + 0x80);
    uint32_t dst_top = read32(self_addr + 0x7c);
    uint32_t height = dst_bottom - dst_top;
    uint32_t width = dst_right - dst_left;
    uint32_t dst_pitch = read32(self_addr + 0x28);
    uint32_t dst_advance = dst_pitch - (width << 2);
    uint32_t src_right = read32(self_addr + 0x70);
    uint32_t src_top = read32(self_addr + 0x6c);
    uint32_t src_pitch = read32(source + 0x28);
    uint32_t src_pixels = read32(source + 8);
    uint32_t dst_start = dst_pitch * dst_top + dst_left * 4u + read32(self_addr + 8);
    uint32_t src_start = src_top * src_pitch + src_right * 4u + src_pixels;
    unsigned char unscaled = read8(self_addr + 0x89);

    if (unscaled == 1) {
        uint32_t src_left = read32(self_addr + 0x68);
        uint32_t row_skip = (src_left << 30) - src_left + src_right;
        uint32_t row_advance = src_pitch + row_skip * 4u;
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t rows = height;

        do {
            uint32_t cols = width;
            do {
                uint32_t color = read32(src - 4);
                src -= 4;
                uint32_t dst_color = read32(dst);
                write32(dst, (color & 0x00ffffffu) | (dst_color & 0xff000000u));
                dst += 4;
                cols--;
            } while (cols != 0);

            dst += dst_advance;
            src += row_advance;
            rows--;
        } while (rows != 0);
    } else {
        uint32_t x_step = read32(self_addr + 0x98);
        uint32_t y_step = read32(self_addr + 0xa8);
        uint32_t x_error = read32(self_addr + 0x8c);
        uint32_t y_error = read32(self_addr + 0x9c);
        uint32_t x_add = read32(self_addr + 0x90);
        uint32_t y_add = read32(self_addr + 0xa0);
        uint32_t x_wrap = read32(self_addr + 0x94);
        uint32_t y_wrap = read32(self_addr + 0xa4);
        uint32_t col_step = (0u - x_step) << 2;
        uint32_t row_step = y_step * src_pitch;
        uint32_t y_acc = y_error;
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t rows = height;

        do {
            uint32_t row_src = src;
            uint32_t x_acc = x_error;
            uint32_t cols = width;

            do {
                uint32_t color = read32(src - 4);
                src += col_step;
                uint32_t dst_color = read32(dst);
                write32(dst, (color & 0x00ffffffu) | (dst_color & 0xff000000u));
                dst += 4;

                uint32_t x_next = x_acc + x_add;
                uint32_t x_carry = x_next < x_acc;
                x_acc = x_next;
                if (x_carry) {
                    src -= 4;
                    x_acc -= x_wrap;
                }
                cols--;
            } while (cols != 0);

            src = row_src + row_step;
            dst += dst_advance;

            uint32_t y_next = y_acc + y_add;
            uint32_t y_carry = y_next < y_acc;
            y_acc = y_next;
            if (y_carry) {
                src += src_pitch;
                y_acc -= y_wrap;
            }
            rows--;
        } while (rows != 0);
    }

    return 0;
}
