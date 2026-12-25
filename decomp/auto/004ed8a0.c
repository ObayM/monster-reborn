#include "../pixels.h"

/* blends the pixel at self towards the source by the source's own alpha, and clears the alpha byte */
GAME_FN(0x4ed8a0, THISCALL, uint32_t, Pixel32_MixOwnAlphaBgr, (uint8_t *self, const uint8_t *src, uint32_t alpha)) {
    uint32_t level = ALPHA_OF(src[3]);
    uint32_t blk = level << 9;

    uint8_t t0 = self[0];
    uint8_t r0 = t0 + TAB8(DIFF_TABLE, blk + src[0] - t0);
    uint8_t t1 = self[1];
    self[0] = r0;
    uint8_t r1 = t1 + TAB8(DIFF_TABLE, blk + src[1] - t1);
    uint8_t t2 = self[2];
    self[1] = r1;
    uint8_t r2 = t2 + TAB8(DIFF_TABLE, blk + src[2] - t2);
    self[3] = 0;
    self[2] = r2;

    return (uint32_t)(uintptr_t)self;
}
