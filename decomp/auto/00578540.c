#include "../decomp.h"

/* builds a packed event word from two card records and fires the follow-up handlers */
GAME_FN(0x578540, CDECLCALL, void, sub_578540, (uint32_t p1, uint32_t p2, uint16_t *p3, uint16_t *p4)) {
    uint32_t n = p2;
    uint32_t a, s, flags, t, u, v;

    if (n == 0) return;
    if ((int32_t)n > 0xffff) n = 0xffff;

    flags = *p4;
    a = p1 ^ ((p1 ^ n) & 0xffff);

    if (flags & 0x40) {
        t = *p3;
        a &= 0xff00ffff;
        u = t & 1;
        t = ((t & 0xe) << 3) | u;
        t = (t << 16) | a;
        s = 0x1000000 - ((flags & 1) << 24);
        t &= 0xffffff;
        s ^= t;
        s &= 0xfffffff;
        s |= 0x50000000;
    } else if (flags & 0x80) {
        t = flags & 0xffff;
        u = t & 1;
        t &= 0xe;
        s = (((u | 0x50) << 5) | t) << 3;
        s |= u;
        s = (s << 16) | (a & 0xffff);
    } else {
        t = flags & 0xffff;
        u = *p3;
        s = ((((t & 0xe) << 3) | (t & 1)) << 5) | (u & 0xe);
        s <<= 3;
        s |= (u & 1);
        s = (s << 16) | (a & 0xffff);
    }

    CALL_CDECL(0x5b9170, ((p1 != 0) ? 0x8000u : 0u) | 0x43u, n, 0, 1);

    if (((s >> 8) & 0xf0000) != (s & 0xf0000)) {
        uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)p3[1]) & 0xffff;
        int hit = 0;
        if (id > 0x20a) {
            if (id == 0x530 || id == 0x5e7) hit = 1;
        } else {
            if (id == 0x20a || id == 0x71 || id == 0xdb) hit = 1;
        }
        if (hit) {
            uint32_t x = (((s & 0xffff3840u) | 0x3840u) << 15) | ((s >> 4) & 0xf0000) | (uint32_t)p3[1];
            CALL_CDECL(0x5ba490, x, (uint32_t)((uint8_t *)p3)[1], s);
        }
        if (((s >> 16) & 0xf) != p1) {
            uint32_t i;
            uint32_t sel = (0xffffffffu - p1) & 1;
            uint32_t base = 0xa56044u + sel * 849u * 4u;
            for (i = 5; (int32_t)i <= 10; i++, base += 0x90) {
                uint32_t e = GAME_VAR(uint32_t, base) & 0xfff;
                uint32_t r = CALL_CDECL(0x4022e0, e);
                if ((uint16_t)r == 0x415) {
                    uint32_t w = GAME_VAR(uint32_t, base + 0x8c);
                    uint32_t b6 = GAME_VAR(uint8_t, base + 6);
                    if ((((b6 >> 1) & ~(w >> 5) & ~(w >> 1)) & 1) != 0) {
                        uint32_t d = GAME_VAR(uint32_t, base);
                        uint32_t c = ((i & 0x1f) | 0x1c20) << 16;
                        uint32_t m = ((0u - (p1 + 1)) << 31) & 0x9c200000u;
                        uint32_t cnt = ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2;
                        CALL_CDECL(0x5ba490, c | m | (e & 0xffff), cnt, s);
                    }
                }
            }
        }
    }

    {
        uint16_t id2 = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)p4[1]);
        if (id2 == 0x2da && (*(uint8_t *)p4 & 0xc0) == 0) {
            uint32_t hi = (s >> 24) & 0xf;
            uint32_t sh = s >> 28;
            uint16_t r = (uint16_t)CALL_CDECL(0x56d560, hi, sh);
            if (r != 0xffff) {
                CALL_CDECL(0x578390, hi, (uint32_t)p4[1], sh);
                CALL_CDECL(0x5784e0, 1 - hi, s & 0xffff);
            }
        }
    }

    CALL_CDECL(0x598590, (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1), 0xe, s);
}
