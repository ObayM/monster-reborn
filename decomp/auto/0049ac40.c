#include "../decomp.h"

static uint32_t BlendPixel_49ac40(uint32_t src, uint32_t dst)
{
    uint32_t a = ((src & dst) << 1) + ((src ^ dst) & 0x00fefefeu);
    uint32_t b = (a & 0x01010100u) >> 8;
    uint32_t c = (b + 0x007f7f7fu) ^ 0x007f7f7fu;
    return ((src + dst) - c) | c;
}

/* Blits a rectangular region with colour-keyed per-pixel blending and two selectable scan modes */
GAME_FN(0x49ac40, THISCALL, uint32_t, Canvas_FlipAddKeyed, (uint8_t *self, uint8_t *arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    uint32_t surf_addr;
    uint8_t *surface;
    uint32_t width, height, row_delta, stride;
    uint32_t src_init, dst_addr;

    surf_addr = FIELD(uint32_t, arg1, 8);
    surface = (uint8_t *)(uintptr_t)surf_addr;

    if (CALL(Canvas_ClipFlipBlit, self, arg1, arg2, arg3, arg4, arg5, arg6) != 0)
        return 0;

    width = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    height = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    row_delta = FIELD(uint32_t, self, 0x28) - (width << 2);
    stride = FIELD(uint32_t, surface, 0x28);

    src_init = FIELD(uint32_t, self, 0x6c) * stride
             + (FIELD(uint32_t, self, 0x70) << 2)
             + FIELD(uint32_t, surface, 8);
    dst_addr = FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c)
             + (FIELD(uint32_t, self, 0x78) << 2)
             + FIELD(uint32_t, self, 8);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t key = FIELD(uint32_t, surface, 0x50);
        uint32_t s68 = FIELD(uint32_t, self, 0x68);
        uint32_t t = (s68 << 30) - s68;
        uint32_t row_step;
        uint32_t src_addr = src_init;
        uint32_t inner = width;
        uint32_t outer = height;

        t += FIELD(uint32_t, self, 0x70);
        row_step = stride + (t << 2);

        do {
            do {
                uint32_t src = *(uint32_t *)(uintptr_t)(src_addr - 4u);
                src_addr -= 4u;
                if (src != key) {
                    uint32_t dst = *(uint32_t *)(uintptr_t)dst_addr;
                    *(uint32_t *)(uintptr_t)dst_addr = BlendPixel_49ac40(src, dst);
                }
                dst_addr += 4u;
                inner--;
            } while (inner != 0);

            dst_addr += row_delta;
            src_addr += row_step;
            inner = width;
            outer--;
        } while (outer != 0);
    } else {
        uint32_t key = FIELD(uint32_t, surface, 0x50);
        uint32_t p98 = FIELD(uint32_t, self, 0x98);
        uint32_t inner_delta = (0u - p98) << 2;
        uint32_t outer_add = FIELD(uint32_t, self, 0xa8) * stride;
        uint32_t inner_init = FIELD(uint32_t, self, 0x8c);
        uint32_t outer_acc = FIELD(uint32_t, self, 0x9c);
        uint32_t inner_inc = FIELD(uint32_t, self, 0x90);
        uint32_t outer_inc = FIELD(uint32_t, self, 0xa0);
        uint32_t inner_corr = FIELD(uint32_t, self, 0x94);
        uint32_t outer_corr = FIELD(uint32_t, self, 0xa4);
        uint32_t src_addr = src_init;
        uint32_t inner = width;
        uint32_t outer = height;
        uint32_t inner_acc;

        do {
            uint32_t row_base = src_addr;
            inner_acc = inner_init;

            do {
                uint32_t src = *(uint32_t *)(uintptr_t)(src_addr - 4u);
                if (src != key) {
                    uint32_t dst = *(uint32_t *)(uintptr_t)dst_addr;
                    *(uint32_t *)(uintptr_t)dst_addr = BlendPixel_49ac40(src, dst);
                }

                src_addr += inner_delta;
                dst_addr += 4u;

                {
                    uint32_t old = inner_acc;
                    inner_acc += inner_inc;
                    if (inner_acc < old) {
                        src_addr -= 4u;
                        inner_acc -= inner_corr;
                    }
                }
                inner--;
            } while (inner != 0);

            src_addr = row_base;
            dst_addr += row_delta;
            src_addr += outer_add;

            {
                uint32_t old = outer_acc;
                outer_acc += outer_inc;
                if (outer_acc < old) {
                    src_addr += stride;
                    outer_acc -= outer_corr;
                }
            }

            inner = width;
            outer--;
        } while (outer != 0);
    }

    return 0;
}
