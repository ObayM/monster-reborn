#include "../decomp.h"

/* processes one entry of the per-side card table at 0xa57864 + idx*0x90, posting events and updating state */
GAME_FN(0x578030, CDECLCALL, uint32_t, sub_578030, (void *card, int32_t idx)) {
    uint32_t g, side, u7, base, cardid, pos, bFlag, dword, u9, word6, state, t, u11, p1, p2, p3, b, d2;
    int32_t r;
    int doSound;
    uint16_t x, y, z, z2;

    g = GAME_VAR(uint32_t, 0xa57840);
    if (idx == 0) {
        g &= 0xffff;
        side = g & 1;
        u7 = (g >> 8) & 7;
    } else {
        g &= 0xffff;
        side = (g >> 1) & 1;
        u7 = (g >> 11) & 7;
    }

    base = 0xa57864u + (uint32_t)idx * 0x90u;
    cardid = (*(uint16_t *)base) & 0xfff;

    if ((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)*(uint16_t *)card) == 0x16) {
        if (CALL_CDECL(0x56c460, side, u7) != 0)
            return 0;
    }
    if (cardid == 0)
        return 0;

    r = (int32_t)CALL_CDECL(0x5699c0, 0x453);
    pos = (r > 0) ? 1u : 0u;

    if (pos != 0) {
        bFlag = 0;
    } else {
        x = (uint16_t)CALL_CDECL(0x4022e0, cardid);
        if (x < 0x780) {
            bFlag = 1;
        } else {
            y = (uint16_t)CALL_CDECL(0x4022e0, cardid);
            bFlag = (y > 0x783) ? 1u : 0u;
        }
    }

    dword = *(uint32_t *)base;
    u9 = ((((*(uint8_t *)card >> 0) /* placeholder */, 0)));
    u9 = (((*(uint8_t *)((uint8_t *)card + 2)) & 1) != side) ? 1u : 0u;
    word6 = *(uint16_t *)(base + 6);

    state = (u9 != 0) ? 3u : 2u;

    t = (0xfu - bFlag) & 0xf;
    t = (t << 1) | ((u9 ^ side) & 1);
    t = (t << 2) | (word6 & 2);
    t = (t << 2) | (word6 & 1);
    t |= 2;
    t = (t << 4) | (u7 & 0xf);
    t = (t << 1) | (side & 1);
    t = (t << 8) | ((((dword >> 12) & 1) + ((dword >> 24) & 0x7f) * 2) & 0xff);
    u11 = t;

    p1 = (side != 0) ? 0x8079u : 0x79u;
    p2 = (u7 << 8) | 0xffu;
    p3 = (pos != 0) ? 0x10u : 1u;
    CALL_CDECL(0x5b9170, p1, p2, p3, state);

    if (bFlag != 0) {
        d2 = *(uint32_t *)base;
        CALL_CDECL(0x59d6e0, (d2 >> 12) & 1, 1);
    }

    CALL_CDECL(0x576f40, u11, base);

    doSound = 0;
    z = (uint16_t)CALL_CDECL(0x4022e0, cardid);
    if (z < 0x780) {
        doSound = 1;
    } else {
        z2 = (uint16_t)CALL_CDECL(0x4022e0, cardid);
        doSound = (z2 > 0x783) ? 1 : 0;
    }
    if (doSound) {
        b = GAME_VAR(uint8_t, 0xa577fa) & 1;
        CALL_CDECL(0x598590, b, 0x1c, u11);
    }

    CALL_CDECL(0x577280, base, side, u7, state);
    return 1;
}
