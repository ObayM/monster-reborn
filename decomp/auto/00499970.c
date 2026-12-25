#include "../decomp.h"

static uint32_t LoadU32_499970(uint32_t addr) { return *(uint32_t *)addr; }
static void StoreU32_499970(uint32_t addr, uint32_t val) { *(uint32_t *)addr = val; }

static uint32_t BlendPixel_499970(uint32_t s, uint32_t d) {
    uint32_t t = ~d;
    uint32_t a = (s & t) << 1;
    uint32_t c = (s ^ t) & 0xfefefeu;
    a = (a + c) & 0x01010100u;
    a = (a >> 8) + 0x7f7f7fu;
    a ^= 0x7f7f7fu;
    return (d | a) - (s | a);
}

/* Software-blits a source buffer into a destination buffer, optionally scaling and alpha-blending non-transparent pixels. */
GAME_FN(0x499970, THISCALL, uint32_t, Canvas_DrawSubKeyed,
        (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    uint8_t *arg1p;
    uint8_t *base;
    uint32_t base_stride;
    uint32_t width;
    uint32_t height;
    uint32_t self68x4;
    uint32_t self70x4;
    uint32_t direct_row_step;
    uint32_t self28;
    uint32_t dst_row_step;
    uint32_t src;
    uint32_t dst;

    arg1p = (uint8_t *)arg1;
    base = (uint8_t *)FIELD(uint32_t, arg1p, 8);
    if (CALL(Canvas_ClipBlit, self, arg1, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    width = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    height = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    base_stride = FIELD(uint32_t, base, 0x28);

    self68x4 = FIELD(uint32_t, self, 0x68) << 2;
    self70x4 = FIELD(uint32_t, self, 0x70) << 2;
    direct_row_step = base_stride - self70x4 + self68x4;

    self28 = FIELD(uint32_t, self, 0x28);
    dst_row_step = self28 - (width << 2);

    src = FIELD(uint32_t, self, 0x6c) * base_stride
        + FIELD(uint32_t, base, 8)
        + self68x4;
    dst = self28 * FIELD(uint32_t, self, 0x7c)
        + FIELD(uint32_t, self, 0x78) * 4
        + FIELD(uint32_t, self, 8);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t transparent = FIELD(uint32_t, base, 0x50);
        uint32_t inner = width;
        uint32_t outer = height;

        do {
            do {
                uint32_t s = LoadU32_499970(src);
                src += 4;
                if (s != transparent) {
                    uint32_t d = LoadU32_499970(dst);
                    StoreU32_499970(dst, BlendPixel_499970(s, d));
                }
                dst += 4;
                inner--;
            } while (inner != 0);

            dst += dst_row_step;
            src += direct_row_step;
            inner = width;
            outer--;
        } while (outer != 0);

        return 0;
    } else {
        uint32_t self_a8 = FIELD(uint32_t, self, 0xa8);
        uint32_t row_src_step = self_a8 * base_stride;
        uint32_t horiz_src_step = FIELD(uint32_t, self, 0x98) << 2;
        uint32_t transparent = FIELD(uint32_t, base, 0x50);
        uint32_t horiz_init = FIELD(uint32_t, self, 0x8c);
        uint32_t vert_acc = FIELD(uint32_t, self, 0x9c);
        uint32_t horiz_step = FIELD(uint32_t, self, 0x90);
        uint32_t vert_step = FIELD(uint32_t, self, 0xa0);
        uint32_t horiz_corr = FIELD(uint32_t, self, 0x94);
        uint32_t vert_corr = FIELD(uint32_t, self, 0xa4);
        uint32_t saved_src = src;
        uint32_t outer = height;

        do {
            uint32_t inner = width;
            uint32_t horiz_acc = horiz_init;

            do {
                uint32_t s = LoadU32_499970(src);
                if (s != transparent) {
                    uint32_t d = LoadU32_499970(dst);
                    StoreU32_499970(dst, BlendPixel_499970(s, d));
                }

                src += horiz_src_step;
                dst += 4;

                {
                    uint32_t sum = horiz_acc + horiz_step;
                    uint32_t carry = (sum < horiz_acc);
                    horiz_acc = sum;
                    if (carry) {
                        src += 4;
                        horiz_acc -= horiz_corr;
                    }
                }

                inner--;
            } while (inner != 0);

            src = saved_src;
            dst += dst_row_step;
            src += row_src_step;

            {
                uint32_t sum = vert_acc + vert_step;
                uint32_t carry = (sum < vert_acc);
                vert_acc = sum;
                if (carry) {
                    src += base_stride;
                    vert_acc -= vert_corr;
                }
            }

            saved_src = src;
            outer--;
        } while (outer != 0);

        return 0;
    }
}
