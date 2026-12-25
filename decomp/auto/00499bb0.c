#include "../decomp.h"

static uint32_t sub_Load32_499bb0(uint32_t addr)
{
    return *(uint32_t *)addr;
}

static void sub_Store32_499bb0(uint32_t addr, uint32_t value)
{
    *(uint32_t *)addr = value;
}

static uint32_t sub_BlendPixel_499bb0(uint32_t src, uint32_t dst)
{
    uint32_t m;
    m = ((src & ~dst) << 1) + ((src ^ ~dst) & 0x00fefefeu);
    m = (m & 0x01010100u) >> 8;
    m = (m + 0x007f7f7fu) ^ 0x007f7f7fu;
    return (dst | m) - (src | m);
}

/* blends a scaled rectangular surface region into the destination buffer */
GAME_FN(0x499bb0, THISCALL, uint32_t, BlendSurface_499bb0,
        (uint8_t *self, uint8_t *param2, uint32_t param3, uint32_t param4,
         uint32_t param5, uint32_t param6, uint32_t param7))
{
    uint32_t A_addr;
    uint32_t v;
    uint32_t w, h;
    uint32_t f68, f6c, f70, f78, f7c, f80, f84;
    uint32_t row_stride, dest_base, src_base, dest_stride, src_stride;
    uint32_t mode;

    A_addr = FIELD(uint32_t, param2, 8);
    if (CALL(Rect_AdjustSource, self, param2, param3, param4, param5, param6, param7) != 0)
        return 0;

    v = sub_Load32_499bb0(A_addr + 0x28);

    f78 = FIELD(uint32_t, self, 0x78);
    f80 = FIELD(uint32_t, self, 0x80);
    f7c = FIELD(uint32_t, self, 0x7c);
    f84 = FIELD(uint32_t, self, 0x84);
    w = f80 - f78;
    h = f84 - f7c;

    f68 = FIELD(uint32_t, self, 0x68);
    f70 = FIELD(uint32_t, self, 0x70);
    f6c = FIELD(uint32_t, self, 0x6c);
    row_stride = FIELD(uint32_t, self, 0x28);

    src_stride = v - (f70 << 2) + (f68 << 2);
    dest_stride = row_stride - (w << 2);

    src_base = f6c * v + sub_Load32_499bb0(A_addr + 8) + (f68 << 2);
    dest_base = row_stride * f7c + (f78 << 2) + FIELD(uint32_t, self, 8);

    mode = FIELD(uint8_t, self, 0x89);
    if (mode == 1) {
        uint32_t src = src_base;
        uint32_t dst = dest_base;
        uint32_t inner = w;
        uint32_t outer = h;
        do {
            do {
                uint32_t s = sub_Load32_499bb0(src);
                uint32_t d = sub_Load32_499bb0(dst);
                src += 4;
                sub_Store32_499bb0(dst, sub_BlendPixel_499bb0(s, d));
                dst += 4;
            } while (--inner != 0);
            dst += dest_stride;
            src += src_stride;
            inner = w;
        } while (--outer != 0);
        return 0;
    }

    {
        uint32_t f8c = FIELD(uint32_t, self, 0x8c);
        uint32_t f90 = FIELD(uint32_t, self, 0x90);
        uint32_t f94 = FIELD(uint32_t, self, 0x94);
        uint32_t f98 = FIELD(uint32_t, self, 0x98);
        uint32_t f9c = FIELD(uint32_t, self, 0x9c);
        uint32_t fa0 = FIELD(uint32_t, self, 0xa0);
        uint32_t fa4 = FIELD(uint32_t, self, 0xa4);
        uint32_t fa8 = FIELD(uint32_t, self, 0xa8);
        uint32_t inner_step = f98 << 2;
        uint32_t row_step = fa8 * v;
        uint32_t src = src_base;
        uint32_t dst = dest_base;
        uint32_t inner = w;
        uint32_t outer = h;
        uint32_t row_acc = f9c;
        uint32_t base_src;
        uint32_t col_acc;

        do {
            base_src = src;
            col_acc = f8c;
            do {
                uint32_t s = sub_Load32_499bb0(src);
                uint32_t d = sub_Load32_499bb0(dst);
                sub_Store32_499bb0(dst, sub_BlendPixel_499bb0(s, d));
                src += inner_step;
                dst += 4;
                {
                    uint32_t old_col = col_acc;
                    col_acc = old_col + f90;
                    if (col_acc < old_col) {
                        src += 4;
                        col_acc -= f94;
                    }
                }
            } while (--inner != 0);
            src = base_src + row_step;
            dst += dest_stride;
            inner = w;
            {
                uint32_t old_row = row_acc;
                row_acc = old_row + fa0;
                if (row_acc < old_row) {
                    src += v;
                    row_acc -= fa4;
                }
            }
        } while (--outer != 0);
    }
    return 0;
}
