#include "../decomp.h"

static int32_t Mul32_520b90(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }

/* draws a sprite rotated by angle about a pivot chosen by mode, scaled by a 16.16 factor; builds the source and rotated destination quads then calls the quad blitter */
GAME_FN(0x520b90, THISCALL, uint32_t, Sprite_DrawRotatedScaled_520b90, (void *self, uint32_t *obj, int32_t x, int32_t y, uint32_t angle, int32_t scale, uint32_t mode, int32_t *rectArg, uint32_t extra)) {
    int32_t w, h;
    int32_t *rect = rectArg;
    int32_t sw, sh, pivx, pivy;
    int32_t src[8], dst[8];
    int32_t sinv, cosv, dx, dy, dx2, dy2;

    if (rect == NULL) {
        CALL_THIS(((uint32_t *)*obj)[0x38 / 4], obj, &w, &h);
        rect = (int32_t *)((char *)obj + 0x18);
    } else {
        w = rect[2] - rect[0];
        h = rect[3] - rect[1];
    }
    if (scale == 0) return 0;
    sw = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), w, scale, 0x10000);
    sh = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), h, scale, 0x10000);
    if (sw == 0 || sh == 0) return 0;

    switch (mode) {
    case 0: pivx = x; pivy = y; break;
    case 1: pivx = sw + x; pivy = y; break;
    case 2: pivx = x; pivy = sh + y; break;
    case 3: pivx = sw + x; pivy = sh + y; break;
    case 4: pivx = (sw >> 1) + x; pivy = (sh >> 1) + y; break;
    default: pivx = y; pivy = (int32_t)(uintptr_t)rectArg; break;
    }

    src[0] = rect[0];
    src[1] = rect[1];
    src[2] = rect[2] - 1;
    src[3] = rect[1];
    src[4] = rect[2] - 1;
    src[5] = rect[3] - 1;
    src[6] = rect[0];
    src[7] = rect[3] - 1;

    sinv = GAME_VAR(int32_t, 0xa52ee8 + (((angle - 0x80) & 0x1ff) * 4));
    cosv = GAME_VAR(int32_t, 0xa52ee8 + ((angle & 0x1ff) * 4));

    dx = x - pivx;
    dy = y - pivy;
    dx2 = (sw - pivx) + x;
    dy2 = (sh - pivy) + y;

    dst[0] = ((Mul32_520b90(dx, cosv) - Mul32_520b90(dy, sinv)) >> 16) + pivx;
    dst[1] = ((Mul32_520b90(dy, cosv) + Mul32_520b90(dx, sinv)) >> 16) + pivy;
    dst[2] = ((Mul32_520b90(dx2, cosv) - Mul32_520b90(dy, sinv)) >> 16) + pivx;
    dst[3] = ((Mul32_520b90(dy, cosv) + Mul32_520b90(dx2, sinv)) >> 16) + pivy;
    dst[4] = ((Mul32_520b90(dx2, cosv) - Mul32_520b90(dy2, sinv)) >> 16) + pivx;
    dst[5] = ((Mul32_520b90(dy2, cosv) + Mul32_520b90(dx2, sinv)) >> 16) + pivy;
    dst[6] = ((Mul32_520b90(dx, cosv) - Mul32_520b90(dy2, sinv)) >> 16) + pivx;
    dst[7] = ((Mul32_520b90(dy2, cosv) + Mul32_520b90(dx, sinv)) >> 16) + pivy;

    return CALL_THIS(0x5203c0, self, obj, src, dst, extra, 0, 4);
}
