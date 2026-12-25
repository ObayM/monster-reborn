#include "../types/surface.h"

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
