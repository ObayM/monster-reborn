#include "../types/canvas.h"

/* Masks every pixel of the canvas down to 24 bits, clearing the alpha byte. */
GAME_FN(0x497310, THISCALL, uint32_t, Canvas_ClearAlpha, (Canvas *self)) {
    uint32_t *pixels = (uint32_t *)CALL(Canvas_GetPixels, self);

    /* the bounds are fetched twice; the pixel count is the bottom field of the first times the right field of the second */
    uint32_t height_bounds = CALL(Canvas_GetBounds, self);
    uint32_t width_bounds = CALL(Canvas_GetBounds, self);
    uint32_t count = *(uint32_t *)(height_bounds + 0xc) * *(uint32_t *)(width_bounds + 0x8);

    while (count != 0) {
        *pixels &= 0x00ffffff;
        pixels++;
        count--;
    }
    return 0;
}
