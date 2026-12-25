#include "../decomp.h"

static uint32_t ld32_499f90(uint32_t addr) {
    return *(const uint32_t *)addr;
}

static void st32_499f90(uint32_t addr, uint32_t value) {
    *(uint32_t *)addr = value;
}

static uint8_t ld8_499f90(uint32_t addr) {
    return *(const uint8_t *)addr;
}

/* copies a transformed rectangular region from a source surface into this surface */
GAME_FN(0x499f90, THISCALL, uint32_t, Canvas_Flip, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6))
{
    uint32_t src_info;
    uint32_t x78;
    uint32_t x7c;
    uint32_t x80;
    uint32_t x84;
    uint32_t inner_count;
    uint32_t outer_count;
    uint32_t stride;
    uint32_t row_adjust;
    uint32_t dest_base;
    uint32_t s28;
    uint32_t x6c;
    uint32_t x70;
    uint32_t src_base;
    uint32_t src;
    uint32_t dst;

    src_info = ld32_499f90(a1 + 8);

    if (CALL(Canvas_ClipFlipBlit, self, a1, a2, a3, a4, a5, a6) != 0) {
        return 0;
    }

    x78 = ld32_499f90(self + 0x78);
    x7c = ld32_499f90(self + 0x7c);
    x80 = ld32_499f90(self + 0x80);
    x84 = ld32_499f90(self + 0x84);

    inner_count = x80 - x78;
    outer_count = x84 - x7c;

    stride = ld32_499f90(self + 0x28);
    row_adjust = stride - (inner_count << 2);
    dest_base = ld32_499f90(self + 8) + stride * x7c + x78 * 4;

    s28 = ld32_499f90(src_info + 0x28);
    x6c = ld32_499f90(self + 0x6c);
    x70 = ld32_499f90(self + 0x70);
    src_base = ld32_499f90(src_info + 8) + x6c * s28 + x70 * 4;

    src = src_base;
    dst = dest_base;

    if (ld8_499f90(self + 0x89) == 1) {
        uint32_t f68;
        uint32_t src_row_step;
        uint32_t outer;

        f68 = ld32_499f90(self + 0x68);
        src_row_step = s28 + (((f68 << 30) - f68 + x70) << 2);
        outer = outer_count;

        do {
            uint32_t inner;
            inner = inner_count;

            do {
                uint32_t v;
                v = ld32_499f90(src - 4);
                src -= 4;
                st32_499f90(dst, v);
                dst += 4;
                inner -= 1;
            } while (inner != 0);

            dst += row_adjust;
            src += src_row_step;
            outer -= 1;
        } while (outer != 0);
    } else {
        uint32_t inner_src_step;
        uint32_t outer_src_step;
        uint32_t x_acc_start;
        uint32_t x_step;
        uint32_t x_sub;
        uint32_t y_acc;
        uint32_t y_step;
        uint32_t y_sub;
        uint32_t outer;

        inner_src_step = (0u - ld32_499f90(self + 0x98)) << 2;
        outer_src_step = ld32_499f90(self + 0xa8) * s28;
        x_acc_start = ld32_499f90(self + 0x8c);
        x_step = ld32_499f90(self + 0x90);
        x_sub = ld32_499f90(self + 0x94);
        y_acc = ld32_499f90(self + 0x9c);
        y_step = ld32_499f90(self + 0xa0);
        y_sub = ld32_499f90(self + 0xa4);
        outer = outer_count;

        do {
            uint32_t row_src;
            uint32_t x_acc;
            uint32_t inner;
            uint32_t ysum;

            row_src = src;
            x_acc = x_acc_start;
            inner = inner_count;

            do {
                uint32_t v;
                uint32_t xsum;

                v = ld32_499f90(src - 4);
                src += inner_src_step;
                st32_499f90(dst, v);
                dst += 4;

                xsum = x_acc + x_step;
                if (xsum < x_acc) {
                    src += 0xfffffffc;
                    xsum -= x_sub;
                }
                x_acc = xsum;

                inner -= 1;
            } while (inner != 0);

            src = row_src;
            dst += row_adjust;
            src += outer_src_step;

            ysum = y_acc + y_step;
            if (ysum < y_acc) {
                src += s28;
                ysum -= y_sub;
            }
            y_acc = ysum;

            outer -= 1;
        } while (outer != 0);
    }

    return 0;
}
