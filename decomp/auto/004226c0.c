#include "../types/surface.h"

/* Builds the source and rotated destination quads for an object of size w x h (rotation 0x5a/0xb4/0x10e/other,
 * optional 16.16 scale) and passes them to Surface_BlitQuad */
GAME_FN(0x4226c0, CDECLCALL, uint32_t, Sprite_DrawRotated, (uint32_t self, uint32_t obj, int32_t x, int32_t y, int32_t rot, int32_t scale)) {
    uint32_t surface = obj;
    int32_t width;
    int32_t *height_out = (int32_t *)&obj;   /* SURFACE_GET_SIZE writes the height back into the argument slot */

    VCALL(surface, SURFACE_GET_SIZE, &width, height_out);

    int32_t src_width = width;
    int32_t src_height = *height_out;

    int32_t source[8];
    int32_t dest[8];

    source[0] = 0;
    source[1] = 0;
    source[2] = src_width - 1;
    source[3] = 0;
    source[4] = src_width - 1;
    source[5] = src_height - 1;
    source[6] = 0;
    source[7] = src_height - 1;

    int32_t w = src_width;
    int32_t h = src_height;
    if (scale != 0) {
        w = (int32_t)WIN32(MulDiv, src_width, scale, 0x10000);
        h = (int32_t)WIN32(MulDiv, src_height, scale, 0x10000);
        *height_out = h;
    }

    if (rot == 0x5a) {
        int32_t right = h + x - 1;
        int32_t bottom = w + y - 1;
        dest[1] = y;
        dest[4] = x;
        dest[6] = x;
        dest[0] = right;
        dest[2] = right;
        dest[7] = y;
        dest[3] = bottom;
        dest[5] = bottom;
    } else if (rot == 0xb4) {
        int32_t right = w + x - 1;
        int32_t bottom = h + y - 1;
        dest[2] = x;
        dest[4] = x;
        dest[0] = right;
        dest[1] = bottom;
        dest[3] = bottom;
        dest[5] = y;
        dest[6] = right;
        dest[7] = y;
    } else if (rot == 0x10e) {
        int32_t bottom = w + y - 1;
        int32_t right = h + x - 1;
        dest[0] = x;
        dest[1] = bottom;
        dest[2] = x;
        dest[3] = y;
        dest[4] = right;
        dest[5] = y;
        dest[6] = right;
        dest[7] = bottom;
    } else {
        int32_t right = w + x - 1;
        int32_t bottom = h + y - 1;
        dest[0] = x;
        dest[1] = y;
        dest[2] = right;
        dest[3] = y;
        dest[4] = right;
        dest[5] = bottom;
        dest[6] = x;
        dest[7] = bottom;
    }

    return CALL(Surface_BlitQuad, self, surface, source, dest, 0, 0, 4);
}
