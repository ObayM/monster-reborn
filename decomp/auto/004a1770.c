#include "../decomp.h"

/* blits a rectangle between two canvases reading the source right to left, skipping pixels that match the source's key color */
GAME_FN(0x4a1770, THISCALL, uint32_t, Canvas_FlipRgbKeyed, (
    uint8_t *self, uint8_t *source, uint32_t arg2, uint32_t arg3,
    uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    uint8_t *src_canvas = *(uint8_t **)(source + 8);
    if (CALL(Canvas_ClipFlipBlit, self, (uint32_t)source, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t width  = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    uint32_t height = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    uint32_t dst_gap = FIELD(uint32_t, self, 0x28) - (width << 2);
    uint32_t src_stride = FIELD(uint32_t, src_canvas, 0x28);

    uint32_t dst_addr = FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c)
                      + FIELD(uint32_t, self, 0x78) * 4u
                      + FIELD(uint32_t, self, 0x08);
    uint32_t src_addr = FIELD(uint32_t, self, 0x6c) * src_stride
                      + FIELD(uint32_t, self, 0x70) * 4u
                      + FIELD(uint32_t, src_canvas, 0x08);
    uint32_t key_color = FIELD(uint32_t, src_canvas, 0x50);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t src_adj = src_stride
                         + (FIELD(uint32_t, self, 0x68) * 0x3fffffffu
                            + FIELD(uint32_t, self, 0x70)) * 4u;
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t color = *(uint32_t *)(uintptr_t)(src_addr - 4) & 0xffffffu;
                src_addr -= 4;
                if (color != key_color) {
                    *(uint32_t *)(uintptr_t)dst_addr = color;
                }
                dst_addr += 4;
                cols--;
            } while (cols != 0);
            dst_addr += dst_gap;
            src_addr += src_adj;
            rows--;
        } while (rows != 0);
        return 0;
    }

    uint32_t inner_step  = (0u - FIELD(uint32_t, self, 0x98)) << 2;
    uint32_t src_row_main = FIELD(uint32_t, self, 0xa8) * src_stride;
    uint32_t x_err = FIELD(uint32_t, self, 0x8c);
    uint32_t y_err = FIELD(uint32_t, self, 0x9c);
    uint32_t x_add = FIELD(uint32_t, self, 0x90);
    uint32_t x_wrap = FIELD(uint32_t, self, 0x94);
    uint32_t y_add = FIELD(uint32_t, self, 0xa0);
    uint32_t y_wrap = FIELD(uint32_t, self, 0xa4);

    uint32_t rows = height;
    do {
        uint32_t row_start = src_addr;
        uint32_t err = x_err;
        uint32_t cols = width;
        do {
            uint32_t color = *(uint32_t *)(uintptr_t)(src_addr - 4) & 0xffffffu;
            src_addr += inner_step;
            if (color != key_color) {
                *(uint32_t *)(uintptr_t)dst_addr = color;
            }
            dst_addr += 4;
            uint32_t next = err + x_add;
            if (next < err) {
                src_addr -= 4;
                next -= x_wrap;
            }
            err = next;
            cols--;
        } while (cols != 0);
        src_addr = row_start + src_row_main;
        dst_addr += dst_gap;
        uint32_t next = y_err + y_add;
        if (next < y_err) {
            src_addr += src_stride;
            next -= y_wrap;
        }
        y_err = next;
        rows--;
    } while (rows != 0);

    return 0;
}
