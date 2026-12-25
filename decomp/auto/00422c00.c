#include "../decomp.h"

/* draws a rotated, scaled sprite via a temporary rotated quad */
static int32_t mul_lo(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }
static int32_t add_lo(int32_t a, int32_t b) { return (int32_t)((uint32_t)a + (uint32_t)b); }
static int32_t sub_lo(int32_t a, int32_t b) { return (int32_t)((uint32_t)a - (uint32_t)b); }
static int32_t sar16_i32(int32_t v) {
    uint32_t u = (uint32_t)v;
    if (v < 0) return (int32_t)((u >> 16) | 0xffff0000u);
    return (int32_t)(u >> 16);
}

GAME_FN(0x422c00, CDECLCALL, uint32_t, sub_422c00,
        (uint32_t a1, uint32_t *a2, int32_t x, int32_t y, uint32_t angle,
         int32_t scx, int32_t scy, int32_t flag))
{
    uint8_t *frame;
    int32_t *wh, *P, *S;
    int32_t sx, sy, cs, sn, hx0, hy0, hx1, hy1;
    int32_t v6, v7, v8, v9;

    if (flag >= 0x100) {
        return CALL(Sprite_DrawRotScaled, a1, a2, x, y, angle, scx, scy, 0);
    }

    frame = (uint8_t *)guest_frame();
    wh = (int32_t *)(frame + 0x10);
    P  = (int32_t *)(frame + 0x18);
    S  = (int32_t *)(frame + 0x38);

    CALL_THIS(((uint32_t *)*a2)[0x38 / 4], a2, wh, wh + 1);
    if (scx == 0 || scy == 0) return 0;

    sx = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), (int32_t)((uint32_t)wh[0] - 1u), scx, 0x10000);
    sy = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), (int32_t)((uint32_t)wh[1] - 1u), scy, 0x10000);
    *(volatile int32_t *)(frame + 0x70) = sy;
    if (sx == 0 || sy == 0) return 0;

    v6 = FIELD(int32_t, a2, 0x18);
    v7 = FIELD(int32_t, a2, 0x1c);
    v8 = FIELD(int32_t, a2, 0x20);
    v9 = FIELD(int32_t, a2, 0x24);

    S[0] = v6;
    S[1] = v7;
    S[3] = v7;
    S[6] = v6;
    S[5] = (int32_t)((uint32_t)v9 - 1u);
    S[7] = S[5];
    S[2] = (int32_t)((uint32_t)v8 - 1u);
    S[4] = S[2];

    cs = ((const int32_t *)0xa52ee8)[angle & 0x1ffu];
    sn = ((const int32_t *)0xa52ee8)[(angle - 0x80u) & 0x1ffu];

    hx0 = -(sx / 2);
    hy0 = -(sy / 2);
    hx1 = (int32_t)((uint32_t)sx + 1u) / 2;
    hy1 = (int32_t)((uint32_t)sy + 1u) / 2;

    P[0] = add_lo(sar16_i32(sub_lo(mul_lo(hx0, cs), mul_lo(hy0, sn))), x);
    P[1] = add_lo(sar16_i32(add_lo(mul_lo(hy0, cs), mul_lo(hx0, sn))), y);
    P[2] = add_lo(sar16_i32(sub_lo(mul_lo(hx1, cs), mul_lo(hy0, sn))), x);
    P[3] = add_lo(sar16_i32(add_lo(mul_lo(hy0, cs), mul_lo(hx1, sn))), y);
    P[4] = add_lo(sar16_i32(sub_lo(mul_lo(hx1, cs), mul_lo(hy1, sn))), x);
    P[5] = add_lo(sar16_i32(add_lo(mul_lo(hy1, cs), mul_lo(hx1, sn))), y);
    P[7] = add_lo(sar16_i32(add_lo(mul_lo(hy1, cs), mul_lo(hx0, sn))), y);
    P[6] = add_lo(sar16_i32(sub_lo(mul_lo(hx0, cs), mul_lo(hy1, sn))), x);

    return CALL(Surface_MixPolygon, a1, a2, (uint32_t)flag & 0xffu, S, P, 0, 0, 4);
}
