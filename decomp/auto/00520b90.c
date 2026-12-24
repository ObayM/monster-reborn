#include "../decomp.h"

static int32_t Mul32_520b90(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }
static int32_t Add32_520b90(int32_t a, int32_t b) { return (int32_t)((uint32_t)a + (uint32_t)b); }
static int32_t Sub32_520b90(int32_t a, int32_t b) { return (int32_t)((uint32_t)a - (uint32_t)b); }
static int32_t Sar16_520b90(int32_t a) { return (int32_t)(((uint32_t)a >> 16) | ((a < 0) ? 0xffff0000u : 0u)); }
static int32_t Sar1_520b90(int32_t a) { return (int32_t)(((uint32_t)a >> 1) | ((a < 0) ? 0x80000000u : 0u)); }

/* draws a sprite rotated by angle about a pivot chosen by mode, scaled by a 16.16 factor; builds the source and rotated destination quads then calls the quad blitter */
GAME_FN(0x520b90, THISCALL, uint32_t, Sprite_DrawRotatedScaled_520b90,
        (void *self, uint32_t *obj, int32_t xIn, int32_t yIn, uint32_t angle,
         int32_t scaleIn, uint32_t mode, int32_t *rectArg, uint32_t extra))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t x = xIn;
    int32_t y = yIn;
    int32_t scale = scaleIn;
    int32_t *rectArgSaved = rectArg;
    int32_t *rect;

    *(uint32_t *)(frame + 0x1c) = (uint32_t)(uintptr_t)self;

    if (rectArgSaved == NULL) {
        uint32_t *vtbl = (uint32_t *)*obj;
        rect = (int32_t *)((uint8_t *)obj + 0x18);
        CALL_THIS(vtbl[0x38 / 4], obj, (void *)(frame + 0x10), (void *)(frame + 0x14));
    } else {
        rect = rectArgSaved;
        int32_t w0 = Sub32_520b90(rect[2], rect[0]);
        int32_t h0 = Sub32_520b90(rect[3], rect[1]);
        *(int32_t *)(frame + 0x10) = w0;
        *(int32_t *)(frame + 0x14) = h0;
    }

    int32_t w = *(int32_t *)(frame + 0x10);
    int32_t h = *(int32_t *)(frame + 0x14);

    if (scale == 0) return 0;

    int32_t sw = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), (uint32_t)w, (uint32_t)scale, 0x10000);
    *(int32_t *)(frame + 0x74) = sw;

    int32_t sh = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), (uint32_t)h, (uint32_t)scale, 0x10000);
    *(int32_t *)(frame + 0x18) = sh;

    if (sw == 0 || sh == 0) return 0;

    int32_t pivx, pivy;
    switch (mode) {
    case 0:
        pivx = x;
        pivy = y;
        *(int32_t *)(frame + 0x7c) = pivy;
        break;
    case 1:
        pivx = Add32_520b90(sw, x);
        pivy = y;
        *(int32_t *)(frame + 0x7c) = pivy;
        break;
    case 2:
        pivx = x;
        pivy = Add32_520b90(sh, y);
        *(int32_t *)(frame + 0x7c) = pivy;
        break;
    case 3:
        pivx = Add32_520b90(sw, x);
        pivy = Add32_520b90(sh, y);
        *(int32_t *)(frame + 0x7c) = pivy;
        break;
    case 4:
        pivx = Add32_520b90(Sar1_520b90(sw), x);
        pivy = Add32_520b90(Sar1_520b90(sh), y);
        *(int32_t *)(frame + 0x7c) = pivy;
        break;
    default:
        pivx = y;
        pivy = (int32_t)(uint32_t)(uintptr_t)rectArgSaved;
        break;
    }

    int32_t r0 = rect[0];
    int32_t r1 = rect[1];
    int32_t r2 = rect[2];
    int32_t r3 = rect[3];
    *(int32_t *)(frame + 0x40) = r0;
    *(int32_t *)(frame + 0x48) = Sub32_520b90(r2, 1);
    *(int32_t *)(frame + 0x50) = Sub32_520b90(r2, 1);
    *(int32_t *)(frame + 0x58) = r0;
    *(int32_t *)(frame + 0x44) = r1;
    *(int32_t *)(frame + 0x54) = Sub32_520b90(r3, 1);
    *(int32_t *)(frame + 0x5c) = Sub32_520b90(r3, 1);
    *(int32_t *)(frame + 0x4c) = r1;

    uint32_t idx1 = (angle - 0x80u) & 0x1ffu;
    uint32_t idx2 = angle & 0x1ffu;
    int32_t sinv = GAME_VAR(int32_t, 0xa52ee8 + idx1 * 4);
    int32_t cosv = GAME_VAR(int32_t, 0xa52ee8 + idx2 * 4);

    int32_t dx = Sub32_520b90(x, pivx);
    int32_t dy = Sub32_520b90(y, pivy);
    int32_t dx2 = Add32_520b90(Sub32_520b90(sw, pivx), x);
    *(int32_t *)(frame + 0x68) = dx2;
    int32_t dy2 = Add32_520b90(Sub32_520b90(sh, pivy), y);

    *(int32_t *)(frame + 0x20) = Add32_520b90(Sar16_520b90(Sub32_520b90(Mul32_520b90(dx, cosv), Mul32_520b90(dy, sinv))), pivx);
    *(int32_t *)(frame + 0x24) = Add32_520b90(Sar16_520b90(Add32_520b90(Mul32_520b90(dy, cosv), Mul32_520b90(dx, sinv))), pivy);
    *(int32_t *)(frame + 0x28) = Add32_520b90(Sar16_520b90(Sub32_520b90(Mul32_520b90(dx2, cosv), Mul32_520b90(dy, sinv))), pivx);
    *(int32_t *)(frame + 0x2c) = Add32_520b90(Sar16_520b90(Add32_520b90(Mul32_520b90(dy, cosv), Mul32_520b90(dx2, sinv))), pivy);
    *(int32_t *)(frame + 0x30) = Add32_520b90(Sar16_520b90(Sub32_520b90(Mul32_520b90(dx2, cosv), Mul32_520b90(dy2, sinv))), pivx);
    *(int32_t *)(frame + 0x34) = Add32_520b90(Sar16_520b90(Add32_520b90(Mul32_520b90(dy2, cosv), Mul32_520b90(dx2, sinv))), pivy);
    *(int32_t *)(frame + 0x38) = Add32_520b90(Sar16_520b90(Sub32_520b90(Mul32_520b90(dx, cosv), Mul32_520b90(dy2, sinv))), pivx);
    *(int32_t *)(frame + 0x3c) = Add32_520b90(Sar16_520b90(Add32_520b90(Mul32_520b90(dy2, cosv), Mul32_520b90(dx, sinv))), pivy);

    return CALL_THIS(0x5203c0, self, obj, (void *)(frame + 0x40), (void *)(frame + 0x20), extra, 0, 4);
}
