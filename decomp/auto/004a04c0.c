#include "../types/std.h"

/* Scales and rotates a rectangle's four corners around an anchor, then passes them to the object's render method. */
GAME_FN(0x4a04c0, THISCALL, uint32_t, Canvas_DrawRotated,
        (void *self, void *surface, uint32_t *rect, uint32_t x, uint32_t y,
         uint32_t angle, uint32_t scale, uint32_t anchor, uint32_t extra)) {
    uint32_t width, height;

    if (rect == NULL) {
        (void)VCALL(surface, 0x38, &width, &height);
    } else {
        width = rect[2] - rect[0];
        height = rect[3] - rect[1];
    }

    uint32_t scaledWidth = WIN32(MulDiv, width, scale, 0x10000);
    uint32_t scaledHeight = WIN32(MulDiv, height, scale, 0x10000);

    uint32_t offsetX, offsetY;
    switch (anchor) {
    case 0:
        offsetX = 0;
        offsetY = 0;
        break;
    case 1:
        offsetX = scaledWidth;
        offsetY = 0;
        break;
    case 2:
        offsetX = 0;
        offsetY = scaledHeight;
        break;
    case 3:
        offsetX = scaledWidth;
        offsetY = scaledHeight;
        break;
    case 4:
        offsetX = (uint32_t)((int32_t)scaledWidth >> 1);
        offsetY = (uint32_t)((int32_t)scaledHeight >> 1);
        break;
    default:
        offsetX = (uint32_t)rect;
        offsetY = (uint32_t)rect;
        break;
    }

    uint32_t bottom = y + scaledHeight;
    uint32_t right = x + scaledWidth;
    uint32_t centerX = x + offsetX;
    uint32_t centerY = y + offsetY;
    uint32_t corners[8] = { x, y, right, y, x, bottom, right, bottom };

    uint8_t ready = Canvas_CosinesAReady;
    if (!(ready & 1)) {
        Canvas_CosinesAReady = ready | 1;
        CALL(Cosines_Init, 0x5f3530u);
        CALL(Exit_Register, AT_Canvas_DoNothing2);
    }

    const int32_t *cosines = Math_Cosines;
    uint32_t negAngle = -angle;
    uint32_t sine = cosines[(negAngle - 0x80) & 0x1ff];
    uint32_t cosine = cosines[negAngle & 0x1ff];

    for (int i = 0; i < 4; i++) {
        uint32_t dx = corners[2 * i] - centerX;
        uint32_t dy = corners[2 * i + 1] - centerY;
        uint32_t turnedX = cosine * dx - sine * dy;
        uint32_t turnedY = cosine * dy + sine * dx;
        corners[2 * i] = (uint32_t)((int32_t)turnedX >> 16) + centerX;
        corners[2 * i + 1] = (uint32_t)((int32_t)turnedY >> 16) + centerY;
    }

    return VCALL(self, 0xac, surface, rect, corners, extra);
}
