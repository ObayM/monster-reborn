#include "../decomp.h"

/* draws a rotated, scaled sprite: builds a rotated quad from the source size, then calls the quad blitter */
GAME_FN(0x422c00, CDECLCALL, uint32_t, sub_422c00, (uint32_t a1, uint32_t *a2, int32_t x, int32_t y, uint32_t angle, int32_t scx, int32_t scy, int32_t flag)) {
    int32_t wh[2];
    int32_t P[8];
    int32_t S[8];
    int32_t sx, sy, cs, sn, hx0, hy0, hx1, hy1;

    if (flag >= 0x100) {
        return CALL_CDECL(0x422840, a1, a2, x, y, angle, scx, scy, 0);
    }
    CALL_THIS(((uint32_t *)*a2)[0x38 / 4], a2, &wh[0], &wh[1]);
    if (scx == 0 || scy == 0) return 0;

    sx = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), wh[0] - 1, scx, 0x10000);
    sy = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), wh[1] - 1, scy, 0x10000);
    if (sx == 0 || sy == 0) return 0;

    S[0] = FIELD(int32_t, a2, 0x18);
    S[1] = FIELD(int32_t, a2, 0x1c);
    S[2] = FIELD(int32_t, a2, 0x20) - 1;
    S[3] = S[1];
    S[4] = S[2];
    S[5] = FIELD(int32_t, a2, 0x24) - 1;
    S[6] = S[0];
    S[7] = S[5];

    cs = ((int32_t *)0xa52ee8)[angle & 0x1ff];
    sn = ((int32_t *)0xa52ee8)[(angle - 0x80) & 0x1ff];

    hx0 = -(sx / 2);
    hy0 = -(sy / 2);
    hx1 = (sx + 1) / 2;
    hy1 = (sy + 1) / 2;

#define M(a, b) ((int32_t)((uint32_t)(a) * (uint32_t)(b)))
    P[0] = ((M(hx0, cs) - M(hy0, sn)) >> 16) + x;
    P[1] = ((M(hy0, cs) + M(hx0, sn)) >> 16) + y;
    P[2] = ((M(hx1, cs) - M(hy0, sn)) >> 16) + x;
    P[3] = ((M(hy0, cs) + M(hx1, sn)) >> 16) + y;
    P[4] = ((M(hx1, cs) - M(hy1, sn)) >> 16) + x;
    P[5] = ((M(hy1, cs) + M(hx1, sn)) >> 16) + y;
    P[6] = ((M(hx0, cs) - M(hy1, sn)) >> 16) + x;
    P[7] = ((M(hy1, cs) + M(hx0, sn)) >> 16) + y;
#undef M

    return CALL_CDECL(0x422e30, a1, a2, (uint32_t)flag & 0xff, S, P, 0, 0, 4);
}
