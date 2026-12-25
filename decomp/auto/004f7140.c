#include "../decomp.h"

/* blends one 15-bit pixel toward a color */
static uint16_t BlendPixel15_4f7140(uint16_t px, uint32_t color) {
    uint32_t inverted = (uint32_t)(uint16_t)(~px);
    uint32_t masked = color & 0xffffu;
    uint32_t t;

    t = ((inverted ^ masked) & 0x7bdeu) + (inverted & masked) * 2u;
    t = (t >> 5) & 0x421u;
    t = (t + 0x3defu) ^ 0x3defu;

    return (uint16_t)((t | (uint32_t)px) - (t | masked));
}

/* the same for two 15-bit pixels packed into one 32-bit word */
static uint32_t BlendPixel32_4f7140(uint32_t px, uint32_t color) {
    uint32_t inverted = ~px;
    uint32_t t;

    t = ((inverted ^ color) & 0x7bde7bdeu) + (inverted & color) * 2u;
    t = (t >> 5) & 0x4210421u;
    t = (t + 0x3def3defu) ^ 0x3def3defu;

    return (t | px) - (t | color);
}

/* blends a clamped rectangular region of a 16-bit surface using 15-bit color masks */
GAME_FN(0x4f7140, CDECLCALL, uint32_t, Surface_DarkenRect555,
        (uint32_t unused1, uint8_t *surface, uint32_t unused3,
         uint32_t color16, uint32_t color32, int32_t *inRect))
{
    int32_t rect[4];
    int32_t *bounds;
    uint8_t *pixels;
    uint32_t pitch;
    uint32_t left;
    int32_t top;
    int32_t bottom;
    uint32_t span;
    uint32_t leftover;
    int32_t chunks;
    int32_t pairs;
    uint8_t oddLeft;
    uint8_t oddRight;
    int32_t rowCount;
    uint8_t *row;

    bounds = (int32_t *)CALL(Canvas_ClipRect, surface, rect, inRect);
    pixels = *(uint8_t **)(surface + 4);
    pitch = *(uint32_t *)(surface + 8);

    left = (uint32_t)bounds[0];
    top = bounds[1];
    bottom = bounds[3];

    span = (uint32_t)bounds[2] - left;
    if (left & 1u) {
        span -= 1u;
    }

    leftover = span & 7u;
    chunks = (int32_t)span >> 3;
    pairs = (int32_t)(leftover >> 1);
    oddLeft = (uint8_t)(left & 1u);
    oddRight = (uint8_t)(leftover & 1u);

    if (top >= bottom) {
        return 0;
    }

    row = pixels + (uint32_t)top * pitch + left * 2u;
    rowCount = (int32_t)((uint32_t)bottom - (uint32_t)top);

    do {
        uint8_t *p = row;

        if (oddLeft != 0) {
            uint16_t w = *(uint16_t *)p;
            *(uint16_t *)p = BlendPixel15_4f7140(w, color16);
            p += 2;
        }

        for (int32_t i = chunks; i > 0; --i) {
            uint32_t v;

            v = *(uint32_t *)(p + 0);
            *(uint32_t *)(p + 0) = BlendPixel32_4f7140(v, color32);
            v = *(uint32_t *)(p + 4);
            *(uint32_t *)(p + 4) = BlendPixel32_4f7140(v, color32);
            v = *(uint32_t *)(p + 8);
            *(uint32_t *)(p + 8) = BlendPixel32_4f7140(v, color32);
            v = *(uint32_t *)(p + 12);
            *(uint32_t *)(p + 12) = BlendPixel32_4f7140(v, color32);

            p += 16;
        }

        for (int32_t i = pairs; i > 0; --i) {
            uint32_t v = *(uint32_t *)p;
            *(uint32_t *)p = BlendPixel32_4f7140(v, color32);
            p += 4;
        }

        if (oddRight != 0) {
            uint16_t w = *(uint16_t *)p;
            *(uint16_t *)p = BlendPixel15_4f7140(w, color16);
        }

        row += pitch;
    } while (--rowCount != 0);

    return 0;
}
