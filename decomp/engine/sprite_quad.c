/* Drawing a picture turned or skewed */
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

/* draws a sprite turned by quarter turns, scaling it by scale/65536 when asked to */
GAME_FN(0x422540, CDECLCALL, uint32_t, Sprite_DrawTurned,
        (uint32_t ctx, uint32_t obj, uint32_t x, uint32_t y, uint32_t turn, uint32_t scale)) {
    uint32_t width;
    uint32_t src[8];
    uint32_t dst[8];
    Surface *sprite = (Surface *)obj;
    uint32_t height;

    /* Surface_GetSize writes the height back over the obj argument slot */
    VCALL(sprite, SURFACE_GET_SIZE, &width, &obj);
    height = obj;

    src[0] = 0;
    src[1] = 0;
    src[2] = width - 1;
    src[3] = 0;
    src[4] = width - 1;
    src[5] = height - 1;
    src[6] = 0;
    src[7] = height - 1;

    if (scale != 0) {
        width = WIN32(MulDiv, width, scale, 0x10000);
        obj = WIN32(MulDiv, height, scale, 0x10000);
        height = obj;
    }

    switch (turn) {
    case 0x5a:
        dst[0] = height + x - 1;
        dst[1] = y;
        dst[2] = height + x - 1;
        dst[3] = width + y - 1;
        dst[4] = x;
        dst[5] = width + y - 1;
        dst[6] = x;
        dst[7] = y;
        break;
    case 0xb4:
        dst[0] = width + x - 1;
        dst[1] = height + y - 1;
        dst[2] = x;
        dst[3] = height + y - 1;
        dst[4] = x;
        dst[5] = y;
        dst[6] = width + x - 1;
        dst[7] = y;
        break;
    case 0x10e:
        dst[0] = x;
        dst[1] = width + y - 1;
        dst[2] = x;
        dst[3] = y;
        dst[4] = height + x - 1;
        dst[5] = y;
        dst[6] = height + x - 1;
        dst[7] = width + y - 1;
        break;
    default:
        dst[0] = x;
        dst[1] = y;
        dst[2] = width + x - 1;
        dst[3] = y;
        dst[4] = width + x - 1;
        dst[5] = height + y - 1;
        dst[6] = x;
        dst[7] = height + y - 1;
        break;
    }

    return CALL(Surface_DrawPolygon, ctx, sprite, src, dst, 0, 0, 4);
}
