#include "../decomp.h"

/* Clamps a rectangle and remaps 24-bit pixels through a selected 256-byte lookup table. */
typedef struct PixelBuf PixelBuf;
struct PixelBuf {
    uint32_t field0;  /* 0x00 */
    uint32_t data;    /* 0x04 */
    uint32_t stride;  /* 0x08 */
};
_Static_assert(offsetof(PixelBuf, data) == 4 && offsetof(PixelBuf, stride) == 8, "PixelBuf");

GAME_FN(0x51c390, CDECLCALL, uint32_t, Surface_FadeRectRgb24,
        (uint32_t unused, PixelBuf *pb, int32_t tableIdx, int32_t *rect)) {
    int32_t outRect[4];
    uint32_t ret;
    int32_t *r;
    int32_t left, top, width, bottom, groups, rem;
    uint32_t stride, data, rowAddr, rows, tblBase;

    (void)unused;

    ret = CALL(Canvas_ClipRect, pb, outRect, rect);
    r = (int32_t *)(uintptr_t)ret;

    left = r[0];
    top = r[1];
    width = (int32_t)((uint32_t)r[2] - (uint32_t)r[0]);
    bottom = r[3];

    stride = pb->stride;
    data = pb->data;

    groups = (int32_t)(((uint32_t)width >> 3) | ((width < 0) ? 0xE0000000u : 0u));
    rem = (int32_t)((uint32_t)width & 7u);

    if (top >= bottom)
        return 0;

    rowAddr = data + (uint32_t)top * stride + (uint32_t)left * 3u;
    rows = (uint32_t)bottom - (uint32_t)top;
    tblBase = ADDR(Pixel_MulTable) + ((uint32_t)tableIdx << 8);

    do {
        uint32_t remBase = rowAddr;

        if (groups > 0) {
            uint32_t groupBase = rowAddr;
            int32_t g = groups;

            do {
                for (int i = 0; i < 8; i++) {
                    uint32_t p = groupBase + (uint32_t)i * 3u;
                    uint8_t b0 = *(uint8_t *)(uintptr_t)p;
                    uint8_t b1 = *(uint8_t *)(uintptr_t)(p + 1u);
                    uint8_t b2 = *(uint8_t *)(uintptr_t)(p + 2u);
                    uint32_t m0 = *(uint8_t *)(uintptr_t)(tblBase + b0);
                    uint32_t m1 = *(uint8_t *)(uintptr_t)(tblBase + b1);
                    uint32_t m2 = *(uint8_t *)(uintptr_t)(tblBase + b2);
                    uint32_t edxVal = (i == 0) ? m1 : (uint32_t)b2;

                    CALL_FAST(AT_Pixel24_SetReversed, (uint8_t *)(uintptr_t)p, edxVal, m2, m1, m0);
                }
                groupBase += 0x18u;
                g--;
            } while (g != 0);

            remBase = groupBase;
        }

        if (rem > 0) {
            uint32_t p = remBase;
            int32_t cnt = rem;

            do {
                uint8_t b0 = *(uint8_t *)(uintptr_t)p;
                uint8_t b1 = *(uint8_t *)(uintptr_t)(p + 1u);
                uint8_t b2 = *(uint8_t *)(uintptr_t)(p + 2u);
                uint8_t m0 = *(uint8_t *)(uintptr_t)(tblBase + b0);
                uint8_t m1 = *(uint8_t *)(uintptr_t)(tblBase + b1);
                uint8_t m2 = *(uint8_t *)(uintptr_t)(tblBase + b2);

                *(uint8_t *)(uintptr_t)(p + 1u) = m1;
                *(uint8_t *)(uintptr_t)(p + 2u) = m2;
                *(uint8_t *)(uintptr_t)p = m0;

                p += 3u;
                cnt--;
            } while (cnt != 0);
        }

        rowAddr += stride;
        rows--;
    } while (rows != 0);

    return 0;
}
