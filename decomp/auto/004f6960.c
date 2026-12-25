#include "../decomp.h"

/* the 16-bit canvas this blend draws on; only the fields it touches are known */
typedef struct {
    uint32_t vtbl;              /* 0x00 */
    uint8_t *pixels;            /* 0x04 */
    int32_t pitch;              /* 0x08 */
} Canvas555;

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
        (uint32_t unused1, Canvas555 *canvas, uint32_t unused2, uint32_t color16, uint32_t color32,
         int32_t *source_rect)) {
    int32_t rect[4];
    int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, canvas, rect, source_rect);

    uint8_t *pixels = canvas->pixels;
    int32_t pitch = canvas->pitch;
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

    uint8_t *row = pixels + top * pitch + left * 2;
    for (int32_t y = top; y < bottom; y++) {
        uint16_t *pixel = (uint16_t *)row;
        if (head) {
            *pixel = lighten_555_16(*pixel, color);
            pixel++;
        }
        uint32_t *word = (uint32_t *)pixel;
        for (int32_t i = 0; i < chunks; i++) {
            word[0] = lighten_555_32(word[0], color32);
            word[1] = lighten_555_32(word[1], color32);
            word[2] = lighten_555_32(word[2], color32);
            word[3] = lighten_555_32(word[3], color32);
            word += 4;
        }
        for (int32_t i = 0; i < words; i++) {
            *word = lighten_555_32(*word, color32);
            word++;
        }
        if (tail) {
            *(uint16_t *)word = lighten_555_16(*(uint16_t *)word, color);
        }
        row += pitch;
    }
    return 0;
}
