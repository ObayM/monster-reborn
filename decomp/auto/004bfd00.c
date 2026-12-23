#include "../decomp.h"

typedef struct BlitSetupLocal {
    uint8_t flag;       /* 0x00 */
    uint8_t pad0[3];    /* 0x01 */
    int32_t f50;        /* 0x04 */
    int32_t f4c;        /* 0x08 */
    int32_t f48;        /* 0x0c */
    uint8_t pad1[4];    /* 0x10 */
    int32_t f40;        /* 0x14 */
    int32_t f3c;        /* 0x18 */
    int32_t f38;        /* 0x1c */
    int32_t f34;        /* 0x20 */
    uint8_t pad2[0x10]; /* 0x24 */
    int32_t f20;        /* 0x34 */
    int32_t f1c;        /* 0x38 */
    int32_t f18;        /* 0x3c */
    int32_t f14;        /* 0x40 */
    int32_t f10;        /* 0x44 */
    int32_t fc;         /* 0x48 */
    int32_t f8;         /* 0x4c */
    int32_t f4;         /* 0x50 */
} BlitSetupLocal;

_Static_assert(sizeof(BlitSetupLocal) == 0x54, "BlitSetupLocal size");
_Static_assert(
    offsetof(BlitSetupLocal, flag) == 0x00 &&
    offsetof(BlitSetupLocal, f50) == 0x04 &&
    offsetof(BlitSetupLocal, f4c) == 0x08 &&
    offsetof(BlitSetupLocal, f48) == 0x0c &&
    offsetof(BlitSetupLocal, f40) == 0x14 &&
    offsetof(BlitSetupLocal, f3c) == 0x18 &&
    offsetof(BlitSetupLocal, f38) == 0x1c &&
    offsetof(BlitSetupLocal, f34) == 0x20 &&
    offsetof(BlitSetupLocal, f20) == 0x34 &&
    offsetof(BlitSetupLocal, f1c) == 0x38 &&
    offsetof(BlitSetupLocal, f18) == 0x3c &&
    offsetof(BlitSetupLocal, f14) == 0x40 &&
    offsetof(BlitSetupLocal, f10) == 0x44 &&
    offsetof(BlitSetupLocal, fc) == 0x48 &&
    offsetof(BlitSetupLocal, f8) == 0x4c &&
    offsetof(BlitSetupLocal, f4) == 0x50,
    "BlitSetupLocal offsets"
);

static uint8_t blit_rd8_4bfd00(uint32_t a) {
    return *(const volatile uint8_t *)a;
}

static uint32_t blit_rd32_4bfd00(uint32_t a) {
    return *(const volatile uint32_t *)a;
}

static void blit_wr16_4bfd00(uint32_t a, uint16_t v) {
    *(volatile uint16_t *)a = v;
}

static uint16_t blit_rgb555_4bfd00(uint32_t p) {
    uint8_t b2 = blit_rd8_4bfd00(p + 2);
    uint8_t b1 = blit_rd8_4bfd00(p + 1);
    uint8_t b0 = blit_rd8_4bfd00(p);
    uint32_t v = (((uint32_t)(b2 & 0xF8u)) << 5) | (uint32_t)(b1 & 0xFCu);
    v = (v << 3) | (uint32_t)(b0 >> 3);
    return (uint16_t)v;
}

/* clipped source-to-destination surface conversion/copy into RGB555 */
GAME_FN(0x4bfd00, CDECLCALL, uint32_t, Blit_Convert_4bfd00,
        (uint32_t p1, uint32_t src_surface, uint32_t p3, uint32_t dst_surface, uint32_t p5,
         uint32_t x, uint32_t y, uint32_t src_rect, uint32_t size, uint32_t clip_rect))
{
    BlitSetupLocal setup;
    uint32_t r = CALL_CDECL(0x547180, dst_surface, src_surface, x, y,
                            (uint32_t)&setup, src_rect, size, clip_rect);
    if (r != 0) {
        return 1;
    }

    uint32_t src_pitch = blit_rd32_4bfd00(src_surface + 8);
    uint32_t dst_pitch = blit_rd32_4bfd00(dst_surface + 8);
    int32_t width = (int32_t)((uint32_t)setup.f38 - (uint32_t)setup.f40);
    int32_t height = (int32_t)((uint32_t)setup.f34 - (uint32_t)setup.f3c);

    uint32_t src = blit_rd32_4bfd00(src_surface + 4);
    src += (uint32_t)setup.f4c * src_pitch + (uint32_t)setup.f50 * 4u;

    uint32_t dst = blit_rd32_4bfd00(dst_surface + 4);
    dst += (uint32_t)setup.f3c * dst_pitch + (uint32_t)setup.f40 * 2u;

    if (setup.flag != 0) {
        int32_t groups = width >> 3;
        uint32_t rem = (uint32_t)width & 7u;
        uint32_t dst_adjust = dst_pitch + ((rem - (uint32_t)width) << 1);
        uint32_t src_adjust = src_pitch +
            (((uint32_t)setup.f50 - (uint32_t)setup.f48 + rem) << 2);

        if (height <= 0) {
            return 0;
        }

        int32_t rows = height;
        do {
            int32_t n = groups;
            if (n > 0) {
                do {
                    uint32_t i;
                    for (i = 0; i < 8; i++) {
                        blit_wr16_4bfd00(dst + i * 2u,
                                         blit_rgb555_4bfd00(src + i * 4u));
                    }
                    src += 0x20;
                    dst += 0x10;
                } while (--n != 0);
            }

            if (rem != 0) {
                uint32_t dtmp = dst;
                uint32_t stmp = src;
                uint32_t cnt = rem;
                do {
                    blit_wr16_4bfd00(dtmp, blit_rgb555_4bfd00(stmp));
                    dtmp += 2;
                    stmp += 4;
                } while (--cnt != 0);
            }

            dst += dst_adjust;
            src += src_adjust;
        } while (--rows != 0);

        return 0;
    } else {
        if (height <= 0) {
            return 0;
        }

        uint32_t vert_acc = (uint32_t)setup.f10;
        uint32_t horiz_init = (uint32_t)setup.f20;
        uint32_t horiz_inc = (uint32_t)setup.f1c;
        uint32_t horiz_sub = (uint32_t)setup.f18;
        uint32_t vert_inc = (uint32_t)setup.fc;
        uint32_t vert_sub = (uint32_t)setup.f8;
        uint32_t src_pixel_step = (uint32_t)setup.f14 << 2;
        uint32_t src_row_step = src_pitch * (uint32_t)setup.f4;

        int32_t rows = height;
        do {
            vert_acc += vert_inc;
            if ((vert_acc & 0x80000000u) == 0) {
                src += src_pitch;
                vert_acc -= vert_sub;
            }

            uint32_t saved_src = src;

            if (width > 0) {
                uint32_t horiz_acc = horiz_init;
                uint32_t s = src;
                uint32_t d = dst;
                int32_t cnt = width;
                do {
                    horiz_acc += horiz_inc;
                    if ((horiz_acc & 0x80000000u) == 0) {
                        s += 4;
                        horiz_acc -= horiz_sub;
                    }
                    blit_wr16_4bfd00(d, blit_rgb555_4bfd00(s));
                    s += src_pixel_step;
                    d += 2;
                } while (--cnt != 0);
            }

            dst += dst_pitch;
            src = saved_src + src_row_step;
        } while (--rows != 0);

        return 0;
    }
}
