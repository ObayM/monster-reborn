#include "../types/surface.h"

/* Draws a 3-part wipe: one plain draw of the next screen once progress reaches 0x100, otherwise the
 * current screen above and below a growing centre band of the next one, plus a 32-step edge strip. */
GAME_FN(0x4246f0, CDECLCALL, uint32_t, Transition_DrawWipe,
        (Surface *dst, Surface *next, Surface *current, int32_t x, int32_t y, int32_t progress)) {
    /* one array holds both source rects: rect[1..4] for the band draws, rect[5..8] for the edge strip */
    int32_t rect[9];
    int32_t start = progress;
    int32_t height, half, product, shift, top, bottom, i;

    if (progress < 0)
        return 0;
    if (progress >= 0x100)
        return VCALL(dst, SURFACE_DRAW, next, x, y, 0, 0, 0);

    /* SURFACE_GET_SIZE writes the surface width over rect[0] and the height over progress */
    VCALL(current, SURFACE_GET_SIZE, &rect[0], &progress);
    height = progress;
    half = height / 2;
    rect[2] = 0;
    rect[1] = 0;
    product = (int32_t)((uint32_t)half * (uint32_t)start);
    shift = (int32_t)((uint32_t)product + (uint32_t)((product >> 31) & 0xff)) >> 8;
    rect[3] = rect[0];
    rect[4] = half - shift;

    VCALL(dst, SURFACE_DRAW, current, x, y, &rect[1], 0, 0);

    {
        int32_t band_top = rect[4];
        rect[2] = band_top;
        rect[4] = height / 2 + shift;
        VCALL(dst, SURFACE_DRAW, next, x, band_top + y, &rect[1], 0, 0);
    }

    {
        int32_t band_bottom = rect[4];
        rect[2] = band_bottom;
        rect[4] = height;
        VCALL(dst, SURFACE_DRAW, current, x, band_bottom + y, &rect[1], 0, 0);
    }

    rect[5] = rect[1];
    rect[6] = rect[2];
    rect[7] = rect[3];
    rect[8] = rect[4];

    half = height / 2;
    top = half - shift - 0x20;
    bottom = half + shift + 0x20;

    for (i = 0; i < 0x20; i++) {
        if (i != 0) {
            top = rect[4];
            bottom = rect[6];
        }
        rect[8] = bottom;
        rect[6] = bottom - 1;
        rect[2] = top;
        rect[4] = top + 1;
        CALL_THIS(((uint32_t *)*(uint32_t *)dst)[6], dst, next, x, (uint32_t)(top + y),
                  (uint32_t)(i * 8), (uint32_t)(uintptr_t)&rect[1], 0, 0);
        CALL_THIS(((uint32_t *)*(uint32_t *)dst)[6], dst, next, x, (uint32_t)(rect[6] + y),
                  (uint32_t)(i * 8), (uint32_t)(uintptr_t)&rect[5], 0, 0);
    }
    return 0;
}
