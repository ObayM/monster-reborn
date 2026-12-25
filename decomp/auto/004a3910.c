#include "../decomp.h"

/* Blits a rectangular tile from an image descriptor into a destination buffer,
   handling transparency and two possible coordinate-stepping modes. */

static uint32_t rd32(uint32_t a) { return *(const uint32_t *)(uintptr_t)a; }
static void wr32(uint32_t a, uint32_t v) { *(uint32_t *)(uintptr_t)a = v; }
static uint8_t rd8(uint32_t a) { return *(const uint8_t *)(uintptr_t)a; }

GAME_FN(0x4a3910, THISCALL, uint32_t, Canvas_DrawKeepAlphaKeyed,
        (uint32_t self, uint32_t src_ref, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7)) {
    uint32_t src_img = rd32(src_ref + 8);
    if (CALL(Canvas_ClipBlit, self, src_ref, p3, p4, p5, p6, p7) != 0)
        return 0;

    uint32_t width = rd32(self + 0x80) - rd32(self + 0x78);
    uint32_t height = rd32(self + 0x84) - rd32(self + 0x7c);
    uint32_t img_pitch = rd32(src_img + 0x28);
    uint32_t dst_row_jump = rd32(self + 0x28) - (width << 2);
    uint32_t src_row_jump = (rd32(self + 0x68) << 2) - (rd32(self + 0x70) << 2) + img_pitch;
    uint32_t src_start = rd32(self + 0x6c) * img_pitch + rd32(src_img + 8) + (rd32(self + 0x68) << 2);
    uint32_t dst_start = rd32(self + 0x28) * rd32(self + 0x7c) + (rd32(self + 0x78) << 2) + rd32(self + 8);

    if (rd8(self + 0x89) == 1) {
        uint32_t key = rd32(src_img + 0x50);
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t rows_left = height;
        do {
            uint32_t cols_left = width;
            do {
                uint32_t color = rd32(src);
                src += 4;
                if (color != key) {
                    uint32_t under = rd32(dst);
                    key = under & 0xff000000;
                    wr32(dst, (color & 0xffffff) | key);
                }
                dst += 4;
            } while (--cols_left != 0);
            dst += dst_row_jump;
            src += src_row_jump;
        } while (--rows_left != 0);
    } else {
        uint32_t x_error = rd32(self + 0x8c);
        uint32_t x_add = rd32(self + 0x90);
        uint32_t x_wrap = rd32(self + 0x94);
        uint32_t x_step = rd32(self + 0x98) << 2;
        uint32_t y_error = rd32(self + 0x9c);
        uint32_t y_add = rd32(self + 0xa0);
        uint32_t y_wrap = rd32(self + 0xa4);
        uint32_t y_step = rd32(self + 0xa8) * img_pitch;
        uint32_t key = rd32(src_img + 0x50);
        uint32_t src = src_start;
        uint32_t dst = dst_start;
        uint32_t rows_left = height;
        do {
            uint32_t row_src = src;
            uint32_t x_err = x_error;
            uint32_t cols_left = width;
            do {
                uint32_t color = rd32(src);
                src += x_step;
                if (color != key) {
                    uint32_t under = rd32(dst);
                    wr32(dst, (color & 0xffffff) | (under & 0xff000000));
                }
                dst += 4;
                uint32_t next = x_err + x_add;
                if (next < x_err) {
                    src += 4;
                    x_err = next - x_wrap;
                } else {
                    x_err = next;
                }
            } while (--cols_left != 0);
            src = row_src;
            dst += dst_row_jump;
            src += y_step;
            uint32_t next = y_error + y_add;
            if (next < y_error) {
                src += img_pitch;
                y_error = next - y_wrap;
            } else {
                y_error = next;
            }
        } while (--rows_left != 0);
    }
    return 0;
}
