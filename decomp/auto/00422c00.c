#include "../decomp.h"

/* draws a rotated, scaled sprite: builds a rotated quad from the source size, then calls the quad blitter */
static int32_t g_mul32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }
static int32_t g_add32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a + (uint32_t)b); }
static int32_t g_sub32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a - (uint32_t)b); }
static int32_t g_sar16(int32_t v) {
    uint32_t u = (uint32_t)v;
    if (v < 0) return (int32_t)((u >> 16) | 0xffff0000u);
    return (int32_t)(u >> 16);
}

GAME_FN(0x422c00, CDECLCALL, uint32_t, sub_422c00, (uint32_t a1, uint32_t *a2, int32_t x, int32_t y, uint32_t angle, int32_t scx, int32_t scy, int32_t flag)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *wh = (int32_t *)(frame + 0x10);
    int32_t *P = (int32_t *)(frame + 0x18);
    int32_t *S = (int32_t *)(frame + 0x38);
    int32_t sx, sy, cs, sn, hx0, hy0, hx1, hy1;

    if (flag >= 0x100) {
        return CALL_CDECL(0x422840, a1, a2, (uint32_t)x, (uint32_t)y, angle,
                          (uint32_t)scx, (uint32_t)scy, 0);
    }

    CALL_THIS(((uint32_t *)*a2)[0x38 / 4], a2, wh, wh + 1);
    if (scx == 0 || scy == 0) return 0;

    sx = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), wh[0] - 1, (uint32_t)scx, 0x10000);
    sy = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), wh[1] - 1, (uint32_t)scy, 0x10000);
    *(int32_t *)(frame + 0x70) = sy;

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
    sn = ((int32_t *)0xa52ee8)[(angle - 0x80u) & 0x1ff];

    hx0 = (int32_t)(0u - (uint32_t)(sx / 2));
    hy0 = (int32_t)(0u - (uint32_t)(sy / 2));
    hx1 = ((int32_t)((uint32_t)sx + 1u)) / 2;
    hy1 = ((int32_t)((uint32_t)sy + 1u)) / 2;

    P[0] = g_add32(g_sar16(g_sub32(g_mul32(hx0, cs), g_mul32(hy0, sn))), x);
    P[1] = g_add32(g_sar16(g_add32(g_mul32(hy0, cs), g_mul32(hx0, sn))), y);
    P[2] = g_add32(g_sar16(g_sub32(g_mul32(hx1, cs), g_mul32(hy0, sn))), x);
    P[3] = g_add32(g_sar16(g_add32(g_mul32(hy0, cs), g_mul32(hx1, sn))), y);
    P[4] = g_add32(g_sar16(g_sub32(g_mul32(hx1, cs), g_mul32(hy1, sn))), x);
    P[5] = g_add32(g_sar16(g_add32(g_mul32(hy1, cs), g_mul32(hx1, sn))), y);
    P[6] = g_add32(g_sar16(g_sub32(g_mul32(hx0, cs), g_mul32(hy1, sn))), x);
    P[7] = g_add32(g_sar16(g_add32(g_mul32(hy1, cs), g_mul32(hx0, sn))), y);

    return CALL_CDECL(0x422e30, a1, a2, (uint32_t)flag & 0xffu, S, P, 0, 0, 4);
}
