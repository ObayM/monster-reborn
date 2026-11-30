#include "../decomp.h"

typedef struct BlitOut_501230 {
    char flag;      /* 0x00 */
    char pad[3];
    int sx;         /* 0x04 */
    int sy;         /* 0x08 */
    int sx2;        /* 0x0c */
    int unk10;      /* 0x10 */
    int dx;         /* 0x14 */
    int dy;         /* 0x18 */
    int dx2;        /* 0x1c */
    int dy2;        /* 0x20 */
    int pad24[4];   /* 0x24..0x33 */
    int xacc;       /* 0x34 */
    int xinc;       /* 0x38 */
    int xsub;       /* 0x3c */
    int xstep;      /* 0x40 */
    int yacc;       /* 0x44 */
    int yinc;       /* 0x48 */
    int ysub;       /* 0x4c */
    int ystep;      /* 0x50 */
} BlitOut_501230;
_Static_assert(offsetof(BlitOut_501230, sx) == 4 && offsetof(BlitOut_501230, sy) == 8 &&
               offsetof(BlitOut_501230, sx2) == 0xc && offsetof(BlitOut_501230, dx) == 0x14 &&
               offsetof(BlitOut_501230, dy) == 0x18 && offsetof(BlitOut_501230, dx2) == 0x1c &&
               offsetof(BlitOut_501230, dy2) == 0x20 && offsetof(BlitOut_501230, xacc) == 0x34 &&
               offsetof(BlitOut_501230, xinc) == 0x38 && offsetof(BlitOut_501230, xsub) == 0x3c &&
               offsetof(BlitOut_501230, xstep) == 0x40 && offsetof(BlitOut_501230, yacc) == 0x44 &&
               offsetof(BlitOut_501230, yinc) == 0x48 && offsetof(BlitOut_501230, ysub) == 0x4c &&
               offsetof(BlitOut_501230, ystep) == 0x50 && sizeof(BlitOut_501230) == 0x54, "BlitOut_501230");

static uint32_t blend16_501230(uint32_t d, uint32_t s) {
    uint32_t x = ((((s ^ d) >> 1) & 0x7bef) + (s & d)) & 0x8410;
    int16_t v = (int16_t)(x + 0x3df0);
    uint32_t t = (uint32_t)(uint16_t)(v >> 5) & 0xfbff;
    t = (t + 0x200) ^ 0x3ef;
    return ((s - t + d) | t) & 0xffff;
}

static uint32_t blend32_501230(uint32_t s, uint32_t d) {
    uint32_t x = ((((s ^ d) >> 1) & 0x7bef7bef) + (s & d)) & 0x84108410;
    x += 0x3df7bdf0;
    x = (uint32_t)((int32_t)x >> 5) & 0xfbff7bff;
    x += 0x2004200;
    x ^= 0x3ef7bef;
    return (s - x + d) | x;
}

/* 16bpp alpha-blend blit through a color lookup table, with optional stretch */
GAME_FN(0x501230, CDECLCALL, uint32_t, Blit_BlendTable_501230,
        (uint32_t p1, uint8_t *src_s, uint32_t p3, uint8_t *dst_s, uint32_t p5, uint32_t p6,
         uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10, uint32_t p11, uint32_t p12, uint32_t p13)) {
    BlitOut_501230 o;
    uint16_t *tab = (uint16_t *)0x62ee04;
    int srcpitch, dstpitch, width, rows;
    uint8_t *src, *dst;

    if (CALL_CDECL(0x547180, dst_s, src_s, p9, p10, &o, p11, p12, p13) != 0)
        return 1;

    srcpitch = FIELD(int, src_s, 8);
    dstpitch = FIELD(int, dst_s, 8);
    width = o.dx2 - o.dx;
    rows = o.dy2 - o.dy;
    src = (uint8_t *)(uintptr_t)(o.sy * srcpitch + o.sx * 2 + FIELD(int, src_s, 4));
    dst = (uint8_t *)(uintptr_t)(o.dy * dstpitch + o.dx * 2 + FIELD(int, dst_s, 4));

    if (o.flag == 0) {
        int yacc = o.yacc;
        if (rows <= 0) return 0;
        {
            int base = (int)((p7 & 0xf0) << 12);
            int cnt = rows;
            do {
                uint8_t *rowsrc, *d;
                int xacc, n;
                yacc += o.yinc;
                if (yacc >= 0) {
                    src += srcpitch;
                    yacc -= o.ysub;
                }
                rowsrc = src;
                xacc = o.xacc;
                if (width > 0) {
                    d = dst;
                    n = width;
                    do {
                        uint32_t dp, sp, tv;
                        xacc += o.xinc;
                        if (xacc >= 0) {
                            src += 2;
                            xacc -= o.xsub;
                        }
                        dp = FIELD(uint16_t, d, 0);
                        sp = FIELD(uint16_t, src, 0);
                        d += 2;
                        tv = tab[sp + base];
                        FIELD(uint16_t, d, -2) = (uint16_t)blend16_501230(dp, tv);
                        src += o.xstep * 2;
                        n--;
                    } while (n != 0);
                    src = rowsrc;
                }
                dst += dstpitch;
                src = src + srcpitch * o.ystep;
                cnt--;
            } while (cnt != 0);
        }
        return 0;
    } else {
        int lead = o.dx & 1;
        int w = width;
        int groups, trail, pairs;
        int srcskip, dstskip;
        uint32_t base7 = (p7 & 0xf0) << 12;
        uint32_t base8 = (p8 & 0xf0) << 12;
        if (lead) w = w - 1;
        groups = w >> 3;
        pairs = (w & 7) >> 1;
        trail = (w & 7) & 1;
        srcskip = srcpitch + (o.sx - o.sx2) * 2;
        dstskip = dstpitch - width * 2;
        if (rows <= 0) return 0;
        do {
            if (lead) {
                uint32_t sp = FIELD(uint16_t, src, 0);
                uint32_t dp = FIELD(uint16_t, dst, 0);
                uint32_t tv = tab[base7 + sp];
                dst += 2;
                FIELD(uint16_t, dst, -2) = (uint16_t)blend16_501230(dp, tv);
                src += 2;
            }
            if (groups > 0) {
                int g = groups;
                do {
                    uint32_t v, tmp;
                    v = FIELD(uint32_t, src, 0);
                    tmp = ((uint32_t)tab[(v >> 16) + base8] << 16) + tab[(v & 0xffff) + base8];
                    CALL_THIS(0x4ee700, dst, (uint32_t)(uintptr_t)&tmp);
                    v = FIELD(uint32_t, src, 4);
                    tmp = ((uint32_t)tab[(v >> 16) + base8] << 16) + tab[(v & 0xffff) + base8];
                    CALL_THIS(0x4ee700, dst + 4, (uint32_t)(uintptr_t)&tmp);
                    v = FIELD(uint32_t, src, 8);
                    {
                        uint32_t d = FIELD(uint32_t, dst, 8);
                        uint32_t s = ((uint32_t)tab[(v >> 16) + base8] << 16) + tab[(v & 0xffff) + base8];
                        FIELD(uint32_t, dst, 8) = blend32_501230(s, d);
                    }
                    v = FIELD(uint32_t, src, 12);
                    tmp = ((uint32_t)tab[(v >> 16) + base8] << 16) + tab[(v & 0xffff) + base8];
                    CALL_THIS(0x4ee700, dst + 12, (uint32_t)(uintptr_t)&tmp);
                    dst += 16;
                    src += 16;
                    g--;
                } while (g != 0);
            }
            if (pairs > 0) {
                int pc = pairs;
                do {
                    uint32_t v = FIELD(uint32_t, src, 0);
                    uint32_t d = FIELD(uint32_t, dst, 0);
                    uint32_t s = ((uint32_t)tab[(v >> 16) + base8] << 16) + tab[(v & 0xffff) + base8];
                    dst += 4;
                    src += 4;
                    FIELD(uint32_t, dst, -4) = blend32_501230(s, d);
                    pc--;
                } while (pc != 0);
            }
            if (trail) {
                uint32_t sp = FIELD(uint16_t, src, 0);
                uint32_t dp = FIELD(uint16_t, dst, 0);
                uint32_t tv = tab[base7 + sp];
                dst += 2;
                FIELD(uint16_t, dst, -2) = (uint16_t)blend16_501230(dp, tv);
                src += 2;
            }
            dst += dstskip;
            src += srcskip;
            rows--;
        } while (rows != 0);
        return 0;
    }
}
