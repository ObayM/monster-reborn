#include "../types/surface.h"

/* draws a bitmap rotated about an axis with perspective-like squeeze via a quad blit (calls Surface_DrawPolygon) */
GAME_FN(0x4223f0, CDECLCALL, uint32_t, Sprite_DrawSkewed,
        (uint32_t dev, void *obj, int32_t x, int32_t y, uint32_t ang)) {
    int32_t src[8];
    int32_t dst[8];
    int32_t width;
    int32_t height;
    int32_t tilt;
    int32_t scaled;
    int32_t draw_width;
    int32_t right_height;
    int32_t left_height;
    int32_t right;

    VCALL(obj, SURFACE_GET_SIZE, &width, &height);

    src[0] = 0;
    src[1] = 0;
    src[2] = width - 1;
    src[3] = 0;
    src[4] = width - 1;
    src[5] = height - 1;
    src[6] = 0;
    src[7] = height - 1;

    tilt = Math_Cosines[(ang - 0x80) & 0x1ff] / 2;
    scaled = Math_Cosines[ang & 0x1ff] * width;
    draw_width = (int32_t)((uint32_t)scaled + ((uint32_t)(scaled >> 31) & 0xffff)) >> 16;

    right_height = (int32_t)WIN32(MulDiv, height, 0x10000, tilt + 0x10000);
    left_height = (int32_t)WIN32(MulDiv, height, 0x10000, 0x10000 - tilt);

    right = x + (draw_width - draw_width / 2) - 1;

    dst[0] = x - draw_width / 2;
    dst[1] = y - left_height / 2;
    dst[2] = right;
    dst[3] = y - right_height / 2;
    dst[4] = right;
    dst[5] = (right_height - right_height / 2) + y - 1;
    dst[6] = x - draw_width / 2;
    dst[7] = (left_height - left_height / 2) + y - 1;

    return CALL(Surface_DrawPolygon, dev, obj, src, dst, 0, 0, 4);
}
