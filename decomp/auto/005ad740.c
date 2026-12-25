#include "../decomp.h"

/* updates the packed state word at 0xa55080/0xa55084 from the given fields, then calls two follow-up routines */
GAME_FN(0x5ad740, CDECLCALL, void, sub_5ad740, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, int32_t p5)) {
    uint32_t v, e, idx;
    if ((int32_t)p3 < 0) return;
    v = ((((p2 & 0xff) << 5) | (p3 & 0x1f)) << 1) |
        ((GAME_VAR(uint32_t, 0xa55080) & 0xffffc000u) ^ (p1 & 1));
    if (p5 != 0) {
        v = (v & 0xffff7fffu) | 0x4000;
    } else {
        v = (v & 0xffffbfffu) | 0x8000;
    }
    GAME_VAR(uint32_t, 0xa55080) = v;
    e = CALL(Field_CountActiveBoth, 0x47f);
    v = GAME_VAR(uint32_t, 0xa55080);
    if (e != 0) v |= 0x4000;
    if (p4 != 0) {
        uint32_t b0 = p4 & 0xff;
        uint32_t b1 = (p4 >> 8) & 0xff;
        uint32_t b2 = (p4 >> 16) & 0xff;
        uint32_t t;
        t = (b2 & 0x10) << 1;
        t |= (b1 & 0x10);
        t <<= 1;
        t |= (b0 & 0x10);
        t <<= 2;
        t |= (b2 & 7);
        t <<= 2;
        t |= (b2 & 0x80);
        t <<= 1;
        t |= (b1 & 0x87);
        t <<= 1;
        t |= (b0 & 0x80);
        t <<= 2;
        t |= (b0 & 7);
        t <<= 16;
        GAME_VAR(uint32_t, 0xa55080) = t | (v & 0x8000ffffu);
    } else {
        GAME_VAR(uint32_t, 0xa55080) = v & 0xf1ffffffu;
    }
    idx = p2 + (p1 & 1) * 0x351 ;
    {
        uint32_t old84 = GAME_VAR(uint32_t, 0xa55084) & 0xffff0000u;
        GAME_VAR(uint16_t, 0xa5508c) = 2;
        uint32_t w = GAME_VAR(uint16_t, 0xa5508e);
        w = (w & 0xffe7) | 4;
        uint32_t tv = GAME_VAR(uint32_t, Player_Hand + idx * 4);
        GAME_VAR(uint16_t, 0xa5508e) = (uint16_t)w;
        GAME_VAR(uint32_t, 0xa55084) = (tv & 0xfff) | old84;
    }
    CALL(sub_59d040, p1);
    CALL(sub_5ad8c0);
}
