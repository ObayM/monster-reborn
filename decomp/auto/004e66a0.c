#include "../decomp.h"

/* fills step-sized blocks of a surface with the top-left pixel of each block inside a clamped rectangle */
typedef struct MosaicSurface MosaicSurface;
struct MosaicSurface {
    uint32_t field_00; /* 0x00 */
    uint8_t *pixels;   /* 0x04 */
    int32_t stride;    /* 0x08 */
};
_Static_assert(offsetof(MosaicSurface, pixels) == 4 && offsetof(MosaicSurface, stride) == 8, "MosaicSurface");

GAME_FN(0x4e66a0, CDECLCALL, int32_t, Surface_MosaicRect32, (uint32_t unused, MosaicSurface *surface, int32_t step, int32_t *rect)) {
    int32_t clipped[4];
    int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, surface, clipped, rect);

    int32_t stride = surface->stride;
    int32_t left = bounds[0];
    int32_t top = bounds[1];
    int32_t right = bounds[2];
    int32_t bottom = bounds[3];
    uint32_t base = (uint32_t)surface->pixels;

    if (top >= bottom) {
        return 0;
    }

    uint32_t row_offset = (uint32_t)top * (uint32_t)stride;
    int32_t rows_left = (int32_t)((uint32_t)bottom - (uint32_t)top);
    uint32_t stride_step = (uint32_t)stride * (uint32_t)step;
    int32_t y = top;

    do {
        y = (int32_t)((uint32_t)y + (uint32_t)step);
        int32_t block_h = (y > bottom) ? rows_left : step;

        if (left < right) {
            int32_t cols_left = (int32_t)((uint32_t)right - (uint32_t)left);
            uint32_t block = base + row_offset + (uint32_t)left * 4u;
            int32_t x = left;

            do {
                x = (int32_t)((uint32_t)x + (uint32_t)step);
                int32_t block_w = (x > right) ? cols_left : step;
                uint32_t pixel = *(uint32_t *)block;

                if (block_h > 0) {
                    uint32_t row = block;
                    int32_t rows = block_h;
                    do {
                        if (block_w > 0) {
                            uint32_t dst = row;
                            int32_t cols = block_w;
                            do {
                                *(uint32_t *)dst = pixel;
                                dst += 4u;
                            } while (--cols != 0);
                        }
                        row += (uint32_t)stride;
                    } while (--rows != 0);
                }

                cols_left = (int32_t)((uint32_t)cols_left - (uint32_t)step);
                block += (uint32_t)step * 4u;
            } while (x < right);
        }

        rows_left = (int32_t)((uint32_t)rows_left - (uint32_t)step);
        row_offset += stride_step;
    } while (y < bottom);

    return 0;
}
