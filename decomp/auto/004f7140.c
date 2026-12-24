#include "../decomp.h"

static uint16_t BlendPixel15_4f7140(uint16_t px, uint32_t color) {
    uint32_t u = (uint32_t)(uint16_t)(~px);
    uint32_t c = color & 0xffffu;
    uint32_t t;

    t = ((u ^ c) & 0x7bdeu) + (u & c) * 2u;
    t = (t >> 5) & 0x421u;
    t = (t + 0x3defu) ^ 0x3defu;

    return (uint16_t)((t | (uint32_t)px) - (t | c));
}

static uint32_t BlendPixel32_4f7140(uint32_t px, uint32_t color) {
    uint32_t u = ~px;
    uint32_t t;

    t = ((u ^ color) & 0x7bde7bdeu) + (u & color) * 2u;
    t = (t >> 5) & 0x4210421u;
    t = (t + 0x3def3defu) ^ 0x3def3defu;

    return (t | px) - (t | color);
}

/* blends a clamped rectangular region of a 16-bit surface using 15-bit color masks */
GAME_FN(0x4f7140, CDECLCALL, uint32_t, Surface_BlendRect_4f7140,
        (uint32_t unused1, uint8_t *surface, uint32_t unused3,
         uint32_t color16, uint32_t color32, int32_t *inRect))
{
    int32_t rect[4];
    int32_t *out;
    uint8_t *base;
    uint32_t stride;
    uint32_t x0;
    int32_t y0;
    int32_t y1;
    uint32_t span;
    uint32_t rem;
    int32_t blocks;
    int32_t pairs;
    uint8_t leftFlag;
    uint8_t tailFlag;
    int32_t rows;
    uint8_t *row;

    out = (int32_t *)CALL_THIS(0x496c10, surface, rect, inRect);
    base = *(uint8_t **)(surface + 4);
    stride = *(uint32_t *)(surface + 8);

    x0 = (uint32_t)out[0];
    y0 = out[1];
    y1 = out[3];

    span = (uint32_t)out[2] - x0;
    if (x0 & 1u) {
        span -= 1u;
    }

    rem = span & 7u;
    blocks = (int32_t)span >> 3;
    pairs = (int32_t)(rem >> 1);
    leftFlag = (uint8_t)(x0 & 1u);
    tailFlag = (uint8_t)(rem & 1u);

    if (y0 >= y1) {
        return 0;
    }

    row = base + (uint32_t)y0 * stride + x0 * 2u;
    rows = (int32_t)((uint32_t)y1 - (uint32_t)y0);

    do {
        uint8_t *p = row;

        if (leftFlag != 0) {
            uint16_t w = *(uint16_t *)p;
            *(uint16_t *)p = BlendPixel15_4f7140(w, color16);
            p += 2;
        }

        for (int32_t i = blocks; i > 0; --i) {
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

        if (tailFlag != 0) {
            uint16_t w = *(uint16_t *)p;
            *(uint16_t *)p = BlendPixel15_4f7140(w, color16);
        }

        row += stride;
    } while (--rows != 0);

    return 0;
}
