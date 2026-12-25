#include "../decomp.h"

/* blends a rectangle from a source surface into a destination buffer, with an alternate coordinate-stepped path */
GAME_FN(0x498c20, THISCALL, uint32_t, Canvas_DrawHalf,
        (uint8_t *self, uint8_t *arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7)) {
    uint8_t *base = (uint8_t *)(uintptr_t)FIELD(uint32_t, arg2, 0x8);

    if (CALL(Canvas_ClipBlit, self, arg2, arg3, arg4, arg5, arg6, arg7) != 0) {
        return 0;
    }

    uint32_t width = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    uint32_t height = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);
    uint32_t stride = FIELD(uint32_t, base, 0x28);
    uint32_t f68 = FIELD(uint32_t, self, 0x68);
    uint32_t f70 = FIELD(uint32_t, self, 0x70);

    uint32_t src_row_adjust = stride - (f70 << 2) + (f68 << 2);
    uint32_t dest_row_adjust = FIELD(uint32_t, self, 0x28) - (width << 2);

    uint32_t source_start = FIELD(uint32_t, self, 0x6c) * stride
                          + FIELD(uint32_t, base, 0x8)
                          + (f68 << 2);

    uint32_t dest_start = FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c)
                        + (FIELD(uint32_t, self, 0x78) << 2)
                        + FIELD(uint32_t, self, 0x8);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t src = source_start;
        uint32_t dst = dest_start;
        uint32_t inner = width;
        uint32_t outer = height;

        do {
            do {
                uint32_t s = *(const uint32_t *)(uintptr_t)src;
                uint32_t d = *(const uint32_t *)(uintptr_t)dst;
                *(uint32_t *)(uintptr_t)dst =
                    (s & d) + (((s ^ d) >> 1) & 0x7f7f7f);
                src += 4;
                dst += 4;
            } while (--inner != 0);

            dst += dest_row_adjust;
            src += src_row_adjust;
            inner = width;
        } while (--outer != 0);

        return 0;
    }

    uint32_t src_step = FIELD(uint32_t, self, 0x98) << 2;
    uint32_t row_step = FIELD(uint32_t, self, 0xa8) * stride;
    uint32_t hinit = FIELD(uint32_t, self, 0x8c);
    uint32_t hstep = FIELD(uint32_t, self, 0x90);
    uint32_t hsub = FIELD(uint32_t, self, 0x94);
    uint32_t vinit = FIELD(uint32_t, self, 0x9c);
    uint32_t vstep = FIELD(uint32_t, self, 0xa0);
    uint32_t vsub = FIELD(uint32_t, self, 0xa4);

    uint32_t src_row = source_start;
    uint32_t dst = dest_start;
    uint32_t vacc = vinit;
    uint32_t outer = height;

    do {
        uint32_t src = src_row;
        uint32_t hacc = hinit;
        uint32_t inner = width;

        do {
            uint32_t s = *(const uint32_t *)(uintptr_t)src;
            uint32_t d = *(const uint32_t *)(uintptr_t)dst;
            *(uint32_t *)(uintptr_t)dst =
                (((s ^ d) >> 1) & 0x7f7f7f) + (s & d);

            src += src_step;
            dst += 4;

            uint32_t hsum = hacc + hstep;
            if (hsum < hacc) {
                src += 4;
                hsum -= hsub;
            }
            hacc = hsum;
        } while (--inner != 0);

        dst += dest_row_adjust;
        src_row += row_step;

        uint32_t vsum = vacc + vstep;
        if (vsum < vacc) {
            src_row += stride;
            vsum -= vsub;
        }
        vacc = vsum;
    } while (--outer != 0);

    return 0;
}
