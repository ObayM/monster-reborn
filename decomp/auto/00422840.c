#include "../decomp.h"

static int32_t RotMix_422840(int32_t a, int32_t b, int32_t c, int32_t d, int32_t add) {
    return (int32_t)((uint32_t)a * (uint32_t)b + (uint32_t)c * (uint32_t)d) >> 16;
}

/* draws a rotated, scaled sprite: builds the rotated quad and source rect, then calls the blit routine at 0x51ebd0 */
GAME_FN(0x422840, CDECLCALL, uint32_t, Sprite_DrawRotScaled_422840, (uint32_t ctx, int32_t *obj, int32_t x, int32_t y, uint32_t angle, int32_t sx, int32_t sy, uint32_t extra)) {
    int32_t wh[2];
    int32_t pts[8];
    int32_t src[8];
    int32_t w, h, cs, sn, hw, hh, nw, nh, w2, h2;

    CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0x38 / 4], obj, (uint32_t)(uintptr_t)&wh[0], (uint32_t)(uintptr_t)&wh[1]);
    if (sx == 0 || sy == 0)
        return 0;
    w = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), wh[0] - 1, sx, 0x10000);
    h = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), wh[1] - 1, sy, 0x10000);
    if (w == 0 || h == 0)
        return 0;

    src[0] = obj[6];
    src[1] = obj[7];
    src[2] = obj[8] - 1;
    src[3] = obj[7];
    src[4] = obj[8] - 1;
    src[5] = obj[9] - 1;
    src[6] = obj[6];
    src[7] = obj[9] - 1;

    cs = GAME_VAR(int32_t, 0xa52ee8 + 4 * (angle & 0x1ff));
    sn = GAME_VAR(int32_t, 0xa52ee8 + 4 * ((angle - 0x80) & 0x1ff));

    nw = -(w / 2);
    nh = -(h / 2);
    w2 = (w + 1) / 2;
    h2 = (h + 1) / 2;
    (void)hw; (void)hh;

    pts[0] = (int32_t)((uint32_t)RotMix_422840(nw, cs, -nh, sn, 0) + (uint32_t)x);
    pts[1] = (int32_t)((uint32_t)RotMix_422840(nh, cs, nw, sn, 0) + (uint32_t)y);
    pts[2] = (int32_t)((uint32_t)RotMix_422840(w2, cs, -nh, sn, 0) + (uint32_t)x);
    pts[3] = (int32_t)((uint32_t)RotMix_422840(nh, cs, w2, sn, 0) + (uint32_t)y);
    pts[4] = (int32_t)((uint32_t)RotMix_422840(w2, cs, -h2, sn, 0) + (uint32_t)x);
    pts[5] = (int32_t)((uint32_t)RotMix_422840(h2, cs, w2, sn, 0) + (uint32_t)y);
    pts[6] = (int32_t)((uint32_t)RotMix_422840(nw, cs, -h2, sn, 0) + (uint32_t)x);
    pts[7] = (int32_t)((uint32_t)RotMix_422840(h2, cs, nw, sn, 0) + (uint32_t)y);

    return CALL_THIS(0x51ebd0, ctx, (uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)src, (uint32_t)(uintptr_t)pts, extra, 0, 4);
}
