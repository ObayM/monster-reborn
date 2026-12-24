#include "../decomp.h"

/* blends a span of source pixels into a destination raster using per-channel fixed-point weights */
static uint32_t ror8_32_498df0(uint32_t x) {
    return (x >> 8) | (x << 24);
}

static uint32_t blend_pixel_498df0(uint32_t s, uint32_t d, uint32_t Ah, uint32_t Bh, uint32_t Cm) {
    uint32_t P = ror8_32_498df0(s) & 0xff0000ffu;
    uint64_t prod1 = (uint64_t)P * (uint64_t)Ah;
    uint32_t r1 = (uint32_t)(prod1 & 0xff00u) | (uint32_t)((prod1 >> 56) & 0xffu);

    uint32_t Q = ((s & 0xff0000u) >> 16) | ((d & 0xff0000u) << 8);
    uint64_t prod2 = (uint64_t)Q * (uint64_t)Cm;
    uint32_t r2low = ((uint32_t)(prod2 & 0xff00u)) << 8;
    uint32_t r2high = ((uint32_t)((prod2 >> 56) & 0xffu)) << 16;

    uint32_t X = r1 | r2low;

    uint32_t P3 = ror8_32_498df0(d) & 0xff0000ffu;
    uint64_t prod3 = (uint64_t)P3 * (uint64_t)Bh;
    uint32_t r3 = (uint32_t)(prod3 & 0xff00u) | (uint32_t)((prod3 >> 56) & 0xffu);
    uint32_t Y = r3 | r2high;

    uint32_t t = (((X & Y) << 1) + ((X ^ Y) & 0xfefefeu)) & 0x01010100u;
    uint32_t s2 = (((t >> 8) + 0x7f7f7fu) ^ 0x7f7f7fu);
    return ((X + Y) - s2) | s2;
}

GAME_FN(0x498df0, THISCALL, uint32_t, Raster_BlendSpan_498df0,
        (uint8_t *self, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9))
{
    uint32_t tex = FIELD(uint32_t, (void *)p2, 8);

    if (CALL_THIS(0x4978d0, self, p2, p3, p4, p7, p8, p9) != 0)
        return 0;

    uint32_t S   = FIELD(uint32_t, (void *)tex, 0x28);
    uint32_t t28 = FIELD(uint32_t, self, 0x28);
    uint32_t t68 = FIELD(uint32_t, self, 0x68);
    uint32_t t6c = FIELD(uint32_t, self, 0x6c);
    uint32_t t70 = FIELD(uint32_t, self, 0x70);
    uint32_t t78 = FIELD(uint32_t, self, 0x78);
    uint32_t t7c = FIELD(uint32_t, self, 0x7c);
    uint32_t t80 = FIELD(uint32_t, self, 0x80);
    uint32_t t84 = FIELD(uint32_t, self, 0x84);
    uint32_t t08 = FIELD(uint32_t, self, 0x08);

    uint32_t w = t80 - t78;
    uint32_t h = t84 - t7c;

    uint32_t dest_row_delta = t28 - (w << 2);
    uint32_t src_row_delta  = S - (t70 << 2) + (t68 << 2);
    uint32_t dest_base = t08 + t78 * 4u + t28 * t7c;
    uint32_t src_base  = FIELD(uint32_t, (void *)tex, 8) + t6c * S + (t68 << 2);

    uint32_t Ah = ror8_32_498df0(p6) & 0xff0000ffu;
    uint32_t Bh = ror8_32_498df0(p5) & 0xff0000ffu;
    uint32_t Cm = ((p6 & 0xff0000u) >> 16) | ((p5 & 0xff0000u) << 8);
    uint32_t ck = FIELD(uint32_t, (void *)tex, 0x50);

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint8_t *srcp = (uint8_t *)src_base;
        uint8_t *dstp = (uint8_t *)dest_base;
        uint32_t rows = h;
        do {
            uint32_t inner = w;
            do {
                uint32_t sp = FIELD(uint32_t, srcp, 0);
                srcp += 4;
                if (sp != ck) {
                    uint32_t dp = FIELD(uint32_t, dstp, 0);
                    uint32_t res = blend_pixel_498df0(sp, dp, Ah, Bh, Cm);
                    FIELD(uint32_t, dstp, 0) = res;
                }
                dstp += 4;
                inner--;
            } while (inner != 0);
            dstp += dest_row_delta;
            srcp += src_row_delta;
            rows--;
        } while (rows != 0);
    } else {
        uint32_t t_a8 = FIELD(uint32_t, self, 0xa8);
        uint32_t t_98 = FIELD(uint32_t, self, 0x98);
        uint32_t t_8c = FIELD(uint32_t, self, 0x8c);
        uint32_t t_9c = FIELD(uint32_t, self, 0x9c);
        uint32_t t_90 = FIELD(uint32_t, self, 0x90);
        uint32_t t_a0 = FIELD(uint32_t, self, 0xa0);
        uint32_t t_94 = FIELD(uint32_t, self, 0x94);
        uint32_t t_a4 = FIELD(uint32_t, self, 0xa4);

        uint32_t src_step = t_98 << 2;
        uint32_t outer_src_step = t_a8 * S;

        uint8_t *srcp = (uint8_t *)src_base;
        uint8_t *dstp = (uint8_t *)dest_base;
        uint32_t outer_acc = t_9c;
        uint32_t rows = h;
        do {
            uint8_t *saved_src = srcp;
            uint32_t inner_acc = t_8c;
            uint32_t inner = w;
            do {
                uint32_t sp = FIELD(uint32_t, srcp, 0);
                srcp += src_step;
                if (sp != ck) {
                    uint32_t dp = FIELD(uint32_t, dstp, 0);
                    uint32_t res = blend_pixel_498df0(sp, dp, Ah, Bh, Cm);
                    FIELD(uint32_t, dstp, 0) = res;
                }
                dstp += 4;
                uint64_t sum = (uint64_t)inner_acc + (uint64_t)t_90;
                inner_acc = (uint32_t)sum;
                if (sum >> 32) {
                    srcp += 4;
                    inner_acc -= t_94;
                }
                inner--;
            } while (inner != 0);
            srcp = saved_src;
            dstp += dest_row_delta;
            srcp += outer_src_step;
            uint64_t osum = (uint64_t)outer_acc + (uint64_t)t_a0;
            outer_acc = (uint32_t)osum;
            if (osum >> 32) {
                srcp += S;
                outer_acc -= t_a4;
            }
            rows--;
        } while (rows != 0);
    }
    return 0;
}
