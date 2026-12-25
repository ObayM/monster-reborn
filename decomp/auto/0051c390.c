#include "../decomp.h"

/* Clamps a rectangle and remaps 24-bit pixels through a selected 256-byte lookup table. */
typedef struct PixelBuf PixelBuf;
struct PixelBuf {
    uint32_t unknown_00;    /* 0x00 */
    uint32_t data;          /* 0x04 */
    uint32_t stride;        /* 0x08 */
};
_Static_assert(offsetof(PixelBuf, data) == 4 && offsetof(PixelBuf, stride) == 8, "PixelBuf");

GAME_FN(0x51c390, CDECLCALL, uint32_t, Surface_FadeRectRgb24,
        (uint32_t unused, PixelBuf *pb, int32_t tableIdx, int32_t *rect)) {
    int32_t clipped[4];
    uint32_t result;
    int32_t *bounds;
    int32_t left, top, width, bottom, groups, rest;
    uint32_t stride, data, row, rowCount, table;

    (void)unused;

    result = CALL(Canvas_ClipRect, pb, clipped, rect);
    bounds = (int32_t *)(uintptr_t)result;

    left = bounds[0];
    top = bounds[1];
    width = (int32_t)((uint32_t)bounds[2] - (uint32_t)bounds[0]);
    bottom = bounds[3];

    stride = pb->stride;
    data = pb->data;

    groups = (int32_t)(((uint32_t)width >> 3) | ((width < 0) ? 0xE0000000u : 0u));
    rest = (int32_t)((uint32_t)width & 7u);

    if (top >= bottom)
        return 0;

    row = data + (uint32_t)top * stride + (uint32_t)left * 3u;
    rowCount = (uint32_t)bottom - (uint32_t)top;
    table = ADDR(Pixel_MulTable) + ((uint32_t)tableIdx << 8);

    do {
        uint32_t rowStart = row;

        if (groups > 0) {
            uint32_t group = row;
            int32_t count = groups;

            do {
                for (int i = 0; i < 8; i++) {
                    uint32_t pixel = group + (uint32_t)i * 3u;
                    uint8_t first = *(uint8_t *)(uintptr_t)pixel;
                    uint8_t second = *(uint8_t *)(uintptr_t)(pixel + 1u);
                    uint8_t third = *(uint8_t *)(uintptr_t)(pixel + 2u);
                    uint32_t mapFirst = *(uint8_t *)(uintptr_t)(table + first);
                    uint32_t mapSecond = *(uint8_t *)(uintptr_t)(table + second);
                    uint32_t mapThird = *(uint8_t *)(uintptr_t)(table + third);
                    /* the helper takes mapSecond instead of third only on the first pixel of a group */
                    uint32_t arg = (i == 0) ? mapSecond : (uint32_t)third;

                    CALL_FAST(AT_Pixel24_SetReversed, (uint8_t *)(uintptr_t)pixel, arg, mapThird, mapSecond, mapFirst);
                }
                group += 0x18u;
                count--;
            } while (count != 0);

            rowStart = group;
        }

        if (rest > 0) {
            uint32_t pixel = rowStart;
            int32_t count = rest;

            do {
                uint8_t first = *(uint8_t *)(uintptr_t)pixel;
                uint8_t second = *(uint8_t *)(uintptr_t)(pixel + 1u);
                uint8_t third = *(uint8_t *)(uintptr_t)(pixel + 2u);
                uint8_t mapFirst = *(uint8_t *)(uintptr_t)(table + first);
                uint8_t mapSecond = *(uint8_t *)(uintptr_t)(table + second);
                uint8_t mapThird = *(uint8_t *)(uintptr_t)(table + third);

                *(uint8_t *)(uintptr_t)(pixel + 1u) = mapSecond;
                *(uint8_t *)(uintptr_t)(pixel + 2u) = mapThird;
                *(uint8_t *)(uintptr_t)pixel = mapFirst;

                pixel += 3u;
                count--;
            } while (count != 0);
        }

        row += stride;
        rowCount--;
    } while (rowCount != 0);

    return 0;
}
