#include "../decomp.h"

/* blends one 15-bit pixel halfway toward a color */
static uint16_t BlendPixel555(uint16_t px, uint32_t color) {
    uint32_t inverted = (uint16_t)~px;
    uint32_t masked = color & 0xffff;
    uint32_t t;

    t = ((inverted ^ masked) & 0x7bde) + (inverted & masked) * 2;
    t = (t >> 5) & 0x421;
    t = (t + 0x3def) ^ 0x3def;

    return (t | px) - (t | masked);
}

/* the same for two 15-bit pixels packed into one 32-bit word */
static uint32_t BlendPixelPair555(uint32_t px, uint32_t color) {
    uint32_t inverted = ~px;
    uint32_t t;

    t = ((inverted ^ color) & 0x7bde7bde) + (inverted & color) * 2;
    t = (t >> 5) & 0x4210421;
    t = (t + 0x3def3def) ^ 0x3def3def;

    return (t | px) - (t | color);
}

/* darkens a clamped rectangular region of a 15-bit surface, blending toward the given color */
GAME_FN(0x4f7140, CDECLCALL, uint32_t, Surface_DarkenRect555,
        (uint32_t unused1, uint8_t *surface, uint32_t unused3,
         uint32_t color16, uint32_t color32, int32_t *inRect))
{
    int32_t clipRect[4];
    int32_t *rect;
    uint8_t *pixels;
    uint32_t pitch;
    uint32_t left;
    int32_t top;
    int32_t bottom;
    uint32_t span;
    uint32_t tail;
    int32_t chunks;
    int32_t pairs;
    int32_t rowsLeft;
    uint8_t *row;

    rect = (int32_t *)CALL(Canvas_ClipRect, surface, clipRect, inRect);
    pixels = FIELD(uint8_t *, surface, 0x04);
    pitch = FIELD(uint32_t, surface, 0x08);

    left = rect[0];
    top = rect[1];
    bottom = rect[3];

    span = rect[2] - left;
    if (left & 1) {
        span -= 1;
    }

    tail = span & 7;
    chunks = (int32_t)span >> 3;
    pairs = tail >> 1;

    if (top >= bottom) {
        return 0;
    }

    row = pixels + top * pitch + left * 2;
    rowsLeft = bottom - top;

    do {
        uint8_t *dst = row;

        if (left & 1) {
            uint16_t *pixel = (uint16_t *)dst;
            *pixel = BlendPixel555(*pixel, color16);
            dst += 2;
        }

        uint32_t *quad = (uint32_t *)dst;
        for (int32_t i = chunks; i > 0; --i) {
            quad[0] = BlendPixelPair555(quad[0], color32);
            quad[1] = BlendPixelPair555(quad[1], color32);
            quad[2] = BlendPixelPair555(quad[2], color32);
            quad[3] = BlendPixelPair555(quad[3], color32);
            quad += 4;
        }

        for (int32_t i = pairs; i > 0; --i) {
            quad[0] = BlendPixelPair555(quad[0], color32);
            quad += 1;
        }

        if (tail & 1) {
            uint16_t *pixel = (uint16_t *)quad;
            *pixel = BlendPixel555(*pixel, color16);
        }

        row += pitch;
    } while (--rowsLeft != 0);

    return 0;
}
