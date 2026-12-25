#include "../decomp.h"

/* the fixed lighten blend for one 32-bit word (two 555 pixels) */
static uint32_t lighten_555_32(uint32_t pixels, uint32_t color) {
    uint32_t t = (((pixels ^ color) & 0x7bde7bdeu) + (pixels & color) * 2u) >> 5;
    t &= 0x4210421u;
    t = (t + 0x3def3defu) ^ 0x3def3defu;
    return ((pixels - t) + color) | t;
}

/* the same blend for one 555 pixel */
static uint16_t lighten_555_16(uint16_t pixels, uint16_t color) {
    uint32_t wide_pixels = pixels, wide_color = color;
    uint32_t t = (((wide_pixels ^ wide_color) & 0x7bdeu) + (wide_pixels & wide_color) * 2u) >> 5;
    t &= 0x421u;
    t = (t + 0x3defu) ^ 0x3defu;
    return (uint16_t)(((wide_pixels - t) + wide_color) | t);
}

/* applies a masked 16-bit color blend to a rectangle of pixels in a surface */
GAME_FN(0x4f6960, CDECLCALL, uint32_t, Surface_LightenRect555,
        (uint32_t unused1, uint8_t *canvas, uint32_t unused2, uint32_t color16, uint32_t color32,
         int32_t *source_rect)) {
    int32_t rect[4];
    int32_t *bounds = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, canvas, rect, source_rect);

    uint32_t base = FIELD(uint32_t, canvas, 4);
    int32_t stride = (int32_t)FIELD(uint32_t, canvas, 8);
    int32_t left = bounds[0];
    int32_t top = bounds[1];
    int32_t right = bounds[2];
    int32_t bottom = bounds[3];
    if (top >= bottom)
        return 0;

    uint16_t color = (uint16_t)color16;

    /* each row starts with an odd 16-bit pixel when left is odd, then whole 32-bit words,
     * then possibly one trailing 16-bit pixel */
    int32_t aligned = (right - left) - (left & 1);
    int32_t chunks = aligned >> 3;
    int32_t rest = aligned & 7;
    int32_t words = rest >> 1;
    int32_t tail = rest & 1;
    int32_t head = left & 1;

    uint32_t row = base + (uint32_t)top * (uint32_t)stride + left * 2u;
    for (int32_t y = top; y < bottom; y++) {
        uint8_t *p = (uint8_t *)(uintptr_t)row;
        if (head) {
            *(uint16_t *)p = lighten_555_16(*(uint16_t *)p, color);
            p += 2;
        }
        for (int32_t i = 0; i < chunks; i++) {
            uint32_t *q = (uint32_t *)p;
            q[0] = lighten_555_32(q[0], color32);
            q[1] = lighten_555_32(q[1], color32);
            q[2] = lighten_555_32(q[2], color32);
            q[3] = lighten_555_32(q[3], color32);
            p += 16;
        }
        for (int32_t i = 0; i < words; i++) {
            *(uint32_t *)p = lighten_555_32(*(uint32_t *)p, color32);
            p += 4;
        }
        if (tail) {
            *(uint16_t *)p = lighten_555_16(*(uint16_t *)p, color);
        }
        row += (uint32_t)stride;
    }
    return 0;
}
