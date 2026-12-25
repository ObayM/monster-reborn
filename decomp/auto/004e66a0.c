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
    int32_t *r = (int32_t *)CALL(Canvas_ClipRect, surface, clipped, rect);

    int32_t stride = surface->stride;
    int32_t x1 = r[0];
    int32_t y1 = r[1];
    int32_t x2 = r[2];
    int32_t y2 = r[3];
    uint32_t base = (uint32_t)surface->pixels;

    if (y1 >= y2) {
        return 0;
    }

    uint32_t row_offset = (uint32_t)y1 * (uint32_t)stride;
    int32_t remaining_h = (int32_t)((uint32_t)y2 - (uint32_t)y1);
    uint32_t stride_step = (uint32_t)stride * (uint32_t)step;
    int32_t y = y1;

    do {
        y = (int32_t)((uint32_t)y + (uint32_t)step);
        int32_t block_h = (y > y2) ? remaining_h : step;

        if (x1 < x2) {
            int32_t rem_width = (int32_t)((uint32_t)x2 - (uint32_t)x1);
            uint32_t ptr = base + row_offset + (uint32_t)x1 * 4u;
            int32_t x = x1;

            do {
                x = (int32_t)((uint32_t)x + (uint32_t)step);
                int32_t block_w = (x > x2) ? rem_width : step;
                uint32_t pixel = *(uint32_t *)ptr;

                if (block_h > 0) {
                    uint32_t row = ptr;
                    int32_t hcount = block_h;
                    do {
                        if (block_w > 0) {
                            uint32_t dst = row;
                            int32_t wcount = block_w;
                            do {
                                *(uint32_t *)dst = pixel;
                                dst += 4u;
                            } while (--wcount != 0);
                        }
                        row += (uint32_t)stride;
                    } while (--hcount != 0);
                }

                rem_width = (int32_t)((uint32_t)rem_width - (uint32_t)step);
                ptr += (uint32_t)step * 4u;
            } while (x < x2);
        }

        remaining_h = (int32_t)((uint32_t)remaining_h - (uint32_t)step);
        row_offset += stride_step;
    } while (y < y2);

    return 0;
}
