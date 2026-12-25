#include "../decomp.h"

/* blits a rectangle between two surfaces, with optional flip/step stepping based on self fields */
GAME_FN(0x4a1770, THISCALL, uint32_t, Canvas_FlipRgbKeyed, (
    uint8_t *self, uint8_t *arg1, uint32_t arg2, uint32_t arg3,
    uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    uint8_t *p = *(uint8_t **)(arg1 + 8);
    if (CALL(Canvas_ClipFlipBlit, self, (uint32_t)arg1, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    uint32_t width  = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    uint32_t height = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    uint32_t dst_gap = FIELD(uint32_t, self, 0x28) - (width << 2);
    uint32_t src_stride = FIELD(uint32_t, p, 0x28);

    uint32_t dst_addr = FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c)
                      + FIELD(uint32_t, self, 0x78) * 4u
                      + FIELD(uint32_t, self, 0x08);
    uint32_t src_addr = FIELD(uint32_t, self, 0x6c) * src_stride
                      + FIELD(uint32_t, self, 0x70) * 4u
                      + FIELD(uint32_t, p, 0x08);
    uint32_t trans = FIELD(uint32_t, p, 0x50);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t src_adj = src_stride
                         + (FIELD(uint32_t, self, 0x68) * 0x3fffffffu
                            + FIELD(uint32_t, self, 0x70)) * 4u;
        uint32_t rows = height;
        do {
            uint32_t cols = width;
            do {
                uint32_t v = *(uint32_t *)(uintptr_t)(src_addr - 4) & 0xffffffu;
                src_addr -= 4;
                if (v != trans) {
                    *(uint32_t *)(uintptr_t)dst_addr = v;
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
    uint32_t acc_a = FIELD(uint32_t, self, 0x8c);
    uint32_t acc_b = FIELD(uint32_t, self, 0x9c);
    uint32_t x_step = FIELD(uint32_t, self, 0x90);
    uint32_t x_corr = FIELD(uint32_t, self, 0x94);
    uint32_t y_step = FIELD(uint32_t, self, 0xa0);
    uint32_t y_corr = FIELD(uint32_t, self, 0xa4);

    uint32_t rows = height;
    do {
        uint32_t row_start = src_addr;
        uint32_t acc = acc_a;
        uint32_t cols = width;
        do {
            uint32_t v = *(uint32_t *)(uintptr_t)(src_addr - 4) & 0xffffffu;
            src_addr += inner_step;
            if (v != trans) {
                *(uint32_t *)(uintptr_t)dst_addr = v;
            }
            dst_addr += 4;
            uint32_t sum = acc + x_step;
            if (sum < acc) {
                src_addr -= 4;
                sum -= x_corr;
            }
            acc = sum;
            cols--;
        } while (cols != 0);
        src_addr = row_start + src_row_main;
        dst_addr += dst_gap;
        uint32_t sum2 = acc_b + y_step;
        if (sum2 < acc_b) {
            src_addr += src_stride;
            sum2 -= y_corr;
        }
        acc_b = sum2;
        rows--;
    } while (rows != 0);

    return 0;
}
