#include "../decomp.h"

/* applies a masked 16-bit color blend to a rectangle of pixels in a surface */
static uint32_t mix32_4f6960(uint32_t x, uint32_t c) {
    uint32_t t = (((x ^ c) & 0x7bde7bdeu) + (x & c) * 2u) >> 5;
    t &= 0x4210421u;
    t = (t + 0x3def3defu) ^ 0x3def3defu;
    return ((x - t) + c) | t;
}

static uint16_t mix16_4f6960(uint16_t x, uint16_t c) {
    uint32_t xx = x, cc = c;
    uint32_t t = (((xx ^ cc) & 0x7bdeu) + (xx & cc) * 2u) >> 5;
    t &= 0x421u;
    t = (t + 0x3defu) ^ 0x3defu;
    return (uint16_t)(((xx - t) + cc) | t);
}

GAME_FN(0x4f6960, CDECLCALL, uint32_t, Surface_LightenRect555,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6)) {
    uint32_t rect[4];
    uint32_t *r = (uint32_t *)(uintptr_t)CALL(Canvas_ClipRect, p2, rect, p6);
    uint8_t *obj = (uint8_t *)(uintptr_t)p2;
    int32_t stride = (int32_t)FIELD(uint32_t, obj, 8);
    uint32_t base = FIELD(uint32_t, obj, 4);
    uint32_t left = r[0];
    int32_t top = (int32_t)r[1];
    int32_t bottom = (int32_t)r[3];
    int32_t width = (int32_t)(r[2] - left);
    uint32_t c32 = p5;
    uint16_t c16 = (uint16_t)p4;

    int32_t width2 = (int32_t)((uint32_t)width - (left & 1u));
    int32_t chunks = width2 >> 3;
    int32_t rem = width2 & 7;
    int32_t pairs = rem >> 1;
    int32_t tail = rem & 1;
    uint32_t head = left & 1u;

    if (top < bottom) {
        uint32_t rowp = base + (uint32_t)top * (uint32_t)stride + left * 2u;
        int32_t rows = (int32_t)((uint32_t)bottom - (uint32_t)top);
        do {
            uint8_t *p = (uint8_t *)(uintptr_t)rowp;
            if (head) {
                uint16_t *q = (uint16_t *)p;
                *q = mix16_4f6960(*q, c16);
                p += 2;
            }
            if (chunks > 0) {
                int32_t n = chunks;
                do {
                    uint32_t *q = (uint32_t *)p;
                    q[0] = mix32_4f6960(q[0], c32);
                    q[1] = mix32_4f6960(q[1], c32);
                    q[2] = mix32_4f6960(q[2], c32);
                    q[3] = mix32_4f6960(q[3], c32);
                    p += 16;
                } while (--n != 0);
            }
            if (pairs > 0) {
                int32_t n = pairs;
                do {
                    uint32_t *q = (uint32_t *)p;
                    *q = mix32_4f6960(*q, c32);
                    p += 4;
                } while (--n != 0);
            }
            if (tail) {
                uint16_t *q = (uint16_t *)p;
                *q = mix16_4f6960(*q, c16);
            }
            rowp += (uint32_t)stride;
        } while (--rows != 0);
    }
    return 0;
}
