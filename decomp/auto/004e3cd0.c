#include "../decomp.h"

typedef struct BlitSetup {
    uint8_t flag;       /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    int32_t f04;        /* 0x04 */
    int32_t f08;        /* 0x08 */
    int32_t f0c;        /* 0x0c */
    int32_t f10;        /* 0x10 */
    int32_t f14;        /* 0x14 */
    int32_t f18;        /* 0x18 */
    int32_t f1c;        /* 0x1c */
    int32_t f20;        /* 0x20 */
    int32_t f24;        /* 0x24 */
    int32_t f28;        /* 0x28 */
    int32_t f2c;        /* 0x2c */
    int32_t f30;        /* 0x30 */
    int32_t f34;        /* 0x34 */
    int32_t f38;        /* 0x38 */
    int32_t f3c;        /* 0x3c */
    int32_t f40;        /* 0x40 */
    int32_t f44;        /* 0x44 */
    int32_t f48;        /* 0x48 */
    int32_t f4c;        /* 0x4c */
    int32_t f50;        /* 0x50 */
} BlitSetup;
_Static_assert(offsetof(BlitSetup, flag) == 0x00 &&
               offsetof(BlitSetup, f04) == 0x04 &&
               offsetof(BlitSetup, f08) == 0x08 &&
               offsetof(BlitSetup, f0c) == 0x0c &&
               offsetof(BlitSetup, f14) == 0x14 &&
               offsetof(BlitSetup, f18) == 0x18 &&
               offsetof(BlitSetup, f1c) == 0x1c &&
               offsetof(BlitSetup, f20) == 0x20 &&
               offsetof(BlitSetup, f34) == 0x34 &&
               offsetof(BlitSetup, f38) == 0x38 &&
               offsetof(BlitSetup, f3c) == 0x3c &&
               offsetof(BlitSetup, f40) == 0x40 &&
               offsetof(BlitSetup, f44) == 0x44 &&
               offsetof(BlitSetup, f48) == 0x48 &&
               offsetof(BlitSetup, f4c) == 0x4c &&
               offsetof(BlitSetup, f50) == 0x50 &&
               sizeof(BlitSetup) == 0x54, "BlitSetup");

static uint8_t rd8(uint32_t a) {
    return *(volatile uint8_t *)(uintptr_t)a;
}

static void wr8(uint32_t a, uint8_t v) {
    *(volatile uint8_t *)(uintptr_t)a = v;
}

static uint32_t rd32(uint32_t a) {
    return *(volatile uint32_t *)(uintptr_t)a;
}

static uint8_t lookup_blend(uint8_t alpha, uint8_t src, uint8_t dst) {
    uint32_t idx = ((uint32_t)alpha << 9) +
                   (uint32_t)((int32_t)src - (int32_t)dst);
    return rd8(0x60ef03u + idx);
}

static void blend_pixel_group(uint32_t d, uint32_t s) {
    uint8_t alpha = rd8(s + 3);
    uint8_t sv, dv, res;

    sv = rd8(s + 2);
    dv = rd8(d + 2);
    wr8(d + 2, (uint8_t)(lookup_blend(alpha, sv, dv) + dv));

    sv = rd8(s + 1);
    dv = rd8(d + 1);
    wr8(d + 1, (uint8_t)(lookup_blend(alpha, sv, dv) + dv));

    sv = rd8(s);
    dv = rd8(d);
    res = (uint8_t)(lookup_blend(alpha, sv, dv) + dv);
    wr8(d + 3, 0);
    wr8(d, res);
}

static void blend_pixel_tail(uint32_t d, uint32_t s) {
    uint8_t alpha = rd8(s + 3);
    uint8_t sv, dv, res;

    sv = rd8(s + 2);
    dv = rd8(d + 2);
    wr8(d + 2, (uint8_t)(lookup_blend(alpha, sv, dv) + dv));

    sv = rd8(s + 1);
    dv = rd8(d + 1);
    wr8(d + 1, (uint8_t)(lookup_blend(alpha, sv, dv) + dv));

    sv = rd8(s);
    dv = rd8(d);
    res = (uint8_t)(lookup_blend(alpha, sv, dv) + dv);
    wr8(d, res);
    wr8(d + 3, 0);
}

static int32_t asr3(int32_t v) {
    uint32_t u = (uint32_t)v;
    uint32_t r = u >> 3;
    if (u & 0x80000000u) {
        r |= 0xe0000000u;
    }
    return (int32_t)r;
}

/* clipped alpha blit of a source surface onto a destination surface */
GAME_FN(0x4e3cd0, CDECLCALL, uint32_t, Blit_Alpha_4e3cd0,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10)) {
    volatile BlitSetup *setup =
        (volatile BlitSetup *)((uint8_t *)guest_frame() + 0x48);
    uint32_t rc;
    int32_t src_stride, dst_stride;
    int32_t f04, f08, f0c, f14, f18, f1c, f20;
    int32_t f34, f38, f3c, f40, f44, f48, f4c, f50;
    uint8_t flag;
    int32_t width, height;
    uint32_t src_base, dst_base;

    rc = CALL_CDECL(0x547180, p4, p2, p6, p7,
                    (uint32_t)(uintptr_t)(void *)setup, p8, p9, p10);
    if (rc != 0) {
        return 1;
    }

    src_stride = (int32_t)rd32(p2 + 8);
    dst_stride = (int32_t)rd32(p4 + 8);

    flag = setup->flag;
    f04 = setup->f04;
    f08 = setup->f08;
    f0c = setup->f0c;
    f14 = setup->f14;
    f18 = setup->f18;
    f1c = setup->f1c;
    f20 = setup->f20;
    f34 = setup->f34;
    f38 = setup->f38;
    f3c = setup->f3c;
    f40 = setup->f40;
    f44 = setup->f44;
    f48 = setup->f48;
    f4c = setup->f4c;
    f50 = setup->f50;

    width = (int32_t)((uint32_t)f1c - (uint32_t)f14);
    height = (int32_t)((uint32_t)f20 - (uint32_t)f18);

    src_base = rd32(p2 + 4) +
               (uint32_t)f08 * (uint32_t)src_stride +
               ((uint32_t)f04 << 2);
    dst_base = rd32(p4 + 4) +
               (uint32_t)f18 * (uint32_t)dst_stride +
               ((uint32_t)f14 << 2);

    if (flag == 0) {
        uint32_t src_inc = (uint32_t)f40 << 2;
        uint32_t row_src_adv = (uint32_t)src_stride * (uint32_t)f50;
        uint32_t dst_p1;
        int32_t v_acc;
        int32_t rows;

        if (height <= 0) {
            return 0;
        }

        dst_p1 = dst_base + 1;
        v_acc = f44;
        rows = height;

        while (rows != 0) {
            uint32_t s = src_base;
            uint32_t saved_src;

            v_acc = (int32_t)((uint32_t)v_acc + (uint32_t)f48);
            if (v_acc >= 0) {
                s += (uint32_t)src_stride;
                v_acc = (int32_t)((uint32_t)v_acc - (uint32_t)f4c);
            }
            saved_src = s;

            if (width > 0) {
                int32_t h_acc = f34;
                int32_t cnt = width;
                uint32_t dp1 = dst_p1;

                while (cnt != 0) {
                    h_acc = (int32_t)((uint32_t)h_acc + (uint32_t)f38);
                    if (h_acc >= 0) {
                        s += 4;
                        h_acc = (int32_t)((uint32_t)h_acc - (uint32_t)f3c);
                    }

                    blend_pixel_tail(dp1 - 1, s);
                    dp1 += 4;
                    s += src_inc;
                    cnt--;
                }
            }

            src_base = saved_src + row_src_adv;
            dst_p1 += (uint32_t)dst_stride;
            rows--;
        }
        return 0;
    } else {
        int32_t rem = (int32_t)((uint32_t)width & 7u);
        int32_t groups = asr3(width);
        uint32_t src_row_adv;
        uint32_t dst_row_adv;
        uint32_t s = src_base;
        uint32_t d = dst_base;
        int32_t rows;

        src_row_adv = (uint32_t)src_stride +
            ((((uint32_t)f04 - (uint32_t)f0c + (uint32_t)rem) << 2));
        dst_row_adv = (uint32_t)dst_stride +
            ((((uint32_t)rem - (uint32_t)width) << 2));

        if (height <= 0) {
            return 0;
        }

        rows = height;
        while (rows != 0) {
            if (groups > 0) {
                int32_t g = groups;
                while (g != 0) {
                    int32_t k;

                    CALL_THIS(0x4ee0e0, d, s);

                    for (k = 1; k <= 7; k++) {
                        blend_pixel_group(d + (uint32_t)(k * 4),
                                          s + (uint32_t)(k * 4));
                    }

                    d += 0x20;
                    s += 0x20;
                    g--;
                }
            }

            if (rem > 0) {
                uint32_t tail_src = s;
                int32_t k;

                for (k = 0; k < rem; k++) {
                    blend_pixel_tail(d + (uint32_t)(k * 4),
                                     tail_src + (uint32_t)(k * 4));
                }
            }

            s += src_row_adv;
            d += dst_row_adv;
            rows--;
        }
        return 0;
    }
}
