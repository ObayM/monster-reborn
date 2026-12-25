#include "../decomp.h"

typedef struct LockedPixels {
    uint8_t ready;
    uint8_t *pixels;
    int32_t pitch;
} LockedPixels;

/* pixel - color, each byte clamped at 0 */
static uint32_t SubtractPixel(uint32_t pixel, uint32_t color) {
    uint32_t inverted = ~pixel;
    uint32_t shared = inverted & color;
    uint32_t mask = ((inverted ^ color) & 0xfefefe) + shared * 2;
    mask = (mask >> 8) & 0x10101;
    mask = (mask + 0x7f7f7f) ^ 0x7f7f7f;
    return (mask | pixel) - (mask | color);
}

static uint32_t Darkened(uint8_t *p, uint32_t color) {
    return SubtractPixel(*(uint32_t *)p & 0xffffff, color);
}

static void StorePixel(uint8_t *p, uint32_t value) {
    *(uint16_t *)p = value;
    p[2] = value >> 16;
}

/* subtracts a 24-bit color from a clipped rectangle of a 24-bit surface */
GAME_FN(0x4f73a0, CDECLCALL, uint32_t, Surface_DarkenRect24,
        (uint32_t unused, LockedPixels *surface, uint32_t color, int32_t *area)) {
    int32_t clipped[4];
    int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, surface, clipped, area);
    int32_t pitch = surface->pitch;
    uint8_t *pixels = surface->pixels;
    int32_t left = bounds[0];
    int32_t top = bounds[1];
    int32_t width = bounds[2] - left;
    int32_t bottom = bounds[3];
    int32_t blocks = width >> 3;
    int32_t rest = width & 7;
    color &= 0xffffff;

    if (top >= bottom)
        return 0;

    int32_t rows = bottom - top;
    uint8_t *row = (uint8_t *)((uint32_t)pixels + top * pitch + left * 3);

    while (rows != 0) {
        uint8_t *p = row;

        if (blocks > 0) {
            int32_t count = blocks;
            do {
                uint32_t value;
                value = Darkened(p, color);
                CALL(Pixel24_Store, p, value);
                value = Darkened(p + 3, color);
                CALL(Pixel24_Store, p + 3, value);
                value = Darkened(p + 6, color);
                CALL(Pixel24_Store, p + 6, value);
                value = Darkened(p + 9, color);
                CALL(Pixel24_Store, p + 9, value);
                value = Darkened(p + 12, color);
                CALL(Pixel24_Store, p + 12, value);
                value = Darkened(p + 15, color);
                CALL(Pixel24_Store, p + 15, value);
                StorePixel(p + 18, Darkened(p + 18, color));
                StorePixel(p + 21, Darkened(p + 21, color));
                p += 24;
                count--;
            } while (count != 0);
        }

        if (rest > 0) {
            int32_t count = rest;
            do {
                StorePixel(p, Darkened(p, color));
                p += 3;
                count--;
            } while (count != 0);
        }

        row += pitch;
        rows--;
    }

    return 0;
}
