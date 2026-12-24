#include "../decomp.h"

static uint32_t Sar16_4a04c0(uint32_t v) {
    return (v >> 16) | ((v & 0x80000000u) ? 0xffff0000u : 0u);
}

static uint32_t Sar1_4a04c0(uint32_t v) {
    return (v >> 1) | ((v & 0x80000000u) ? 0x80000000u : 0u);
}

/* Scales and rotates a rectangle's four corners around an anchor, then passes them to the object's render method. */
GAME_FN(0x4a04c0, THISCALL, uint32_t, TransformRect_4a04c0,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    *(uint32_t *)(frame + 0x18) = self;

    if (arg2 == 0) {
        uint32_t vtbl = *(uint32_t *)arg1;
        uint32_t method = *(uint32_t *)(vtbl + 0x38);
        (void)CALL_THIS(method, arg1,
                        (uint32_t)(uintptr_t)(frame + 0x10),
                        (uint32_t)(uintptr_t)(frame + 0x14));
    } else {
        uint32_t *rect = (uint32_t *)arg2;
        uint32_t w = rect[2] - rect[0];
        uint32_t h = rect[3] - rect[1];
        *(uint32_t *)(frame + 0x10) = w;
        *(uint32_t *)(frame + 0x14) = h;
    }

    uint32_t width = *(uint32_t *)(frame + 0x10);
    uint32_t scale = *(uint32_t *)(frame + 0x54);

    uint32_t wScaled = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), width, scale, 0x10000u);
    uint32_t height = *(uint32_t *)(frame + 0x14);
    uint32_t hScaled = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), height, scale, 0x10000u);

    uint32_t selector = *(uint32_t *)(frame + 0x58);
    uint32_t offX;
    uint32_t offY;

    switch (selector) {
    case 0:
        offX = 0;
        offY = 0;
        break;
    case 1:
        offX = wScaled;
        offY = 0;
        break;
    case 2:
        offX = 0;
        offY = hScaled;
        break;
    case 3:
        offX = wScaled;
        offY = hScaled;
        break;
    case 4:
        offX = Sar1_4a04c0(wScaled);
        offY = Sar1_4a04c0(hScaled);
        break;
    default: {
        uint32_t d = *(uint32_t *)(frame + 0x44);
        offX = d;
        offY = d;
        break;
    }
    }

    uint32_t rectX = *(uint32_t *)(frame + 0x48);
    uint32_t rectY = *(uint32_t *)(frame + 0x4c);
    uint32_t yh = hScaled + rectY;
    uint32_t xw = wScaled + rectX;
    uint32_t centerX = offX + rectX;

    *(uint32_t *)(frame + 0x1c) = rectX;
    *(uint32_t *)(frame + 0x2c) = rectX;

    uint8_t flag = GAME_VAR(uint8_t, 0x5f3531);

    *(uint32_t *)(frame + 0x30) = yh;
    *(uint32_t *)(frame + 0x38) = yh;

    uint32_t centerY = offY + rectY;

    *(uint32_t *)(frame + 0x20) = rectY;
    *(uint32_t *)(frame + 0x24) = xw;
    *(uint32_t *)(frame + 0x28) = rectY;
    *(uint32_t *)(frame + 0x34) = xw;

    if ((flag & 1u) == 0u) {
        GAME_VAR(uint8_t, 0x5f3531) = (uint8_t)(flag | 1u);
        (void)CALL_THIS(0x55dcf0, 0x5f3530u);
        (void)CALL_CDECL(0x5c387c, 0x4a0680u);
    }

    uint32_t angle = *(uint32_t *)(frame + 0x50);
    uint32_t negAngle = 0u - angle;
    *(uint32_t *)(frame + 0x58) = 4u;

    uint32_t idx1 = (negAngle - 0x80u) & 0x1ffu;
    uint32_t idx2 = negAngle & 0x1ffu;
    uint32_t *table = &GAME_VAR(uint32_t, 0x00a52ee8);

    uint32_t iv1 = table[idx1];
    uint32_t iv2 = table[idx2];

    *(uint32_t *)(frame + 0x48) = iv1;
    *(uint32_t *)(frame + 0x54) = iv2;

    uint32_t *p = (uint32_t *)(frame + 0x20);
    uint32_t count = 4u;

    do {
        uint32_t dx = *(p - 1) - centerX;
        uint32_t dy = *p - centerY;
        uint32_t vx = iv2 * dx - iv1 * dy;
        uint32_t vy = iv2 * dy + iv1 * dx;

        *(p - 1) = Sar16_4a04c0(vx) + centerX;
        *p = Sar16_4a04c0(vy) + centerY;

        p += 2;
        count--;
        *(uint32_t *)(frame + 0x58) = count;
    } while (count != 0u);

    uint32_t finalArg8 = *(uint32_t *)(frame + 0x5c);
    uint32_t finalThis = *(uint32_t *)(frame + 0x18);
    uint32_t vtbl = *(uint32_t *)finalThis;
    uint32_t method = *(uint32_t *)(vtbl + 0xac);
    uint32_t finalArg2 = *(uint32_t *)(frame + 0x44);
    uint32_t finalArg1 = *(uint32_t *)(frame + 0x40);

    return CALL_THIS(method, finalThis, finalArg1, finalArg2,
                     (uint32_t)(uintptr_t)(frame + 0x1c), finalArg8);
}
