#include "../decomp.h"

/* XORs the low 24 bits of pixels in a clamped rectangular region. */
GAME_FN(0x498570, THISCALL, uint32_t, Canvas_InvertRect, (uint8_t *self, int32_t *inRect)) {
    int32_t rect[4];
    int32_t *clip = (int32_t *)CALL(Canvas_ClipRect, self, rect, inRect);
    int32_t x1 = clip[0];
    int32_t y1 = clip[1];
    int32_t x2 = clip[2];
    int32_t y2 = clip[3];

    uint32_t bounds = CALL(Canvas_GetBounds, self);
    int32_t pitch = *(int32_t *)(uintptr_t)(bounds + 8);
    uint32_t pixels = CALL(Canvas_GetPixels, self);

    if (y1 < y2) {
        uint32_t rows = (uint32_t)y2 - (uint32_t)y1;
        uint32_t row_bytes = (uint32_t)pitch << 2;
        uint32_t *pix = (uint32_t *)(pixels + ((uint32_t)y1 * (uint32_t)pitch + (uint32_t)x1) * 4u);

        do {
            if (x1 < x2) {
                uint32_t cols = (uint32_t)x2 - (uint32_t)x1;
                uint32_t *p = pix;
                do {
                    *p ^= 0x00ffffffu;
                    p++;
                } while (--cols != 0);
            }
            pix = (uint32_t *)((uint8_t *)pix + row_bytes);
        } while (--rows != 0);
    }

    return 0;
}
