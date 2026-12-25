#include "../decomp.h"

/* Scales and rotates a rectangle's four corners around an anchor, then passes them to the object's render method. */
GAME_FN(0x4a04c0, THISCALL, uint32_t, TransformRect_4a04c0,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    uint32_t width, height;

    if (arg2 == 0) {
        uint32_t vtbl = *(uint32_t *)arg1;
        uint32_t method = *(uint32_t *)(vtbl + 0x38);
        (void)CALL_THIS(method, arg1, &width, &height);
    } else {
        uint32_t *rect = (uint32_t *)arg2;
        width = rect[2] - rect[0];
        height = rect[3] - rect[1];
    }

    uint32_t wScaled = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), width, arg6, 0x10000u);
    uint32_t hScaled = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), height, arg6, 0x10000u);

    uint32_t offX;
    uint32_t offY;

    switch (arg7) {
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
        offX = (uint32_t)((int32_t)wScaled >> 1);
        offY = (uint32_t)((int32_t)hScaled >> 1);
        break;
    default:
        offX = arg2;
        offY = arg2;
        break;
    }

    uint32_t yh = hScaled + arg4;
    uint32_t xw = wScaled + arg3;
    uint32_t centerX = offX + arg3;
    uint32_t centerY = offY + arg4;
    uint32_t corners[8] = { arg3, arg4, xw, arg4, arg3, yh, xw, yh };

    uint8_t flag = GAME_VAR(uint8_t, 0x5f3531);
    if ((flag & 1u) == 0u) {
        GAME_VAR(uint8_t, 0x5f3531) = (uint8_t)(flag | 1u);
        (void)CALL(Cosines_Init, 0x5f3530u);
        (void)CALL(sub_5c387c, AT_Nothing_4a0680);
    }

    uint32_t negAngle = 0u - arg5;
    uint32_t *table = &GAME_VAR(uint32_t, 0x00a52ee8);
    uint32_t sine = table[(negAngle - 0x80u) & 0x1ffu];
    uint32_t cosine = table[negAngle & 0x1ffu];

    for (int i = 0; i < 4; i++) {
        uint32_t dx = corners[i * 2] - centerX;
        uint32_t dy = corners[i * 2 + 1] - centerY;
        uint32_t vx = cosine * dx - sine * dy;
        uint32_t vy = cosine * dy + sine * dx;

        corners[i * 2] = (uint32_t)((int32_t)vx >> 16) + centerX;
        corners[i * 2 + 1] = (uint32_t)((int32_t)vy >> 16) + centerY;
    }

    uint32_t method = *(uint32_t *)(*(uint32_t *)self + 0xac);
    return CALL_THIS(method, self, arg1, arg2, corners, arg8);
}
