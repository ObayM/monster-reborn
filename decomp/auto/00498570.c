#include "../decomp.h"

/* XORs the low 24 bits of pixels in a clamped rectangular region. */
GAME_FN(0x498570, THISCALL, uint32_t, Canvas_InvertRect, (uint8_t *self, int32_t *in)) {
    int32_t rect[4];
    int32_t *r = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, self, rect, in);
    int32_t x1 = r[0];
    int32_t y1 = r[1];
    int32_t x2 = r[2];
    int32_t y2 = r[3];

    uint32_t pitchObj = CALL(Canvas_GetBounds, self);
    int32_t stride = *(int32_t *)(uintptr_t)(pitchObj + 8);
    uint32_t base = CALL(Canvas_GetPixels, self);

    if (y1 < y2) {
        uint32_t rows = (uint32_t)y2 - (uint32_t)y1;
        uint32_t rowBytes = (uint32_t)stride << 2;
        uint32_t offset = (uint32_t)y1 * (uint32_t)stride + (uint32_t)x1;
        uint32_t pix = base + offset * 4u;

        do {
            if (x1 < x2) {
                uint32_t cols = (uint32_t)x2 - (uint32_t)x1;
                uint32_t p = pix;
                do {
                    uint32_t v = *(uint32_t *)(uintptr_t)p;
                    p += 4;
                    v ^= 0x00ffffffu;
                    *(uint32_t *)(uintptr_t)(p - 4) = v;
                } while (--cols != 0);
            }
            pix += rowBytes;
        } while (--rows != 0);
    }

    return 0;
}
