#include "../types/surface.h"

/* Looks the channels of a clipped rectangle of 24-bit pixels up in one row of Pixel_MulTable.
 * The blitter is handed the surface from its ready field on, so the pixels and pitch sit just past it */
GAME_FN(0x51c390, CDECLCALL, uint32_t, Surface_FadeRectRgb24,
        (uint32_t unused, uint8_t *blit, int32_t level, int32_t *rect)) {
    Surface *surface = (Surface *)(blit - offsetof(Surface, ready));
    int32_t clipped[4];
    uint32_t result;
    int32_t *bounds;
    int32_t left, top, width, bottom, blocks, rest;
    uint32_t stride, data, row, rows, table;

    (void)unused;

    result = CALL(Canvas_ClipRect, blit, clipped, rect);
    bounds = (int32_t *)result;

    left = bounds[0];
    top = bounds[1];
    width = (int32_t)((uint32_t)bounds[2] - (uint32_t)bounds[0]);
    bottom = bounds[3];

    stride = surface->pitch;
    data = (uint32_t)surface->pixels;

    blocks = (int32_t)(((uint32_t)width >> 3) | ((width < 0) ? 0xE0000000u : 0u));
    rest = (int32_t)((uint32_t)width & 7u);

    if (top >= bottom)
        return 0;

    row = data + (uint32_t)top * stride + (uint32_t)left * 3u;
    rows = (uint32_t)bottom - (uint32_t)top;
    table = ADDR(Pixel_MulTable) + ((uint32_t)level << 8);

    do {
        uint32_t start = row;

        if (blocks > 0) {
            uint32_t group = row;
            int32_t count = blocks;

            do {
                for (int i = 0; i < 8; i++) {
                    uint32_t pixel = group + i * 3;
                    uint8_t first = *(uint8_t *)pixel;
                    uint8_t second = *(uint8_t *)(pixel + 1);
                    uint8_t third = *(uint8_t *)(pixel + 2);
                    uint32_t new_first = *(uint8_t *)(table + first);
                    uint32_t new_second = *(uint8_t *)(table + second);
                    uint32_t new_third = *(uint8_t *)(table + third);
                    /* the helper takes new_second instead of third only on the first pixel of a group */
                    uint32_t arg = (i == 0) ? new_second : (uint32_t)third;

                    CALL_FAST(AT_Pixel24_SetReversed, (uint8_t *)pixel, arg, new_third, new_second, new_first);
                }
                group += 8 * 3;
                count--;
            } while (count != 0);

            start = group;
        }

        if (rest > 0) {
            uint32_t pixel = start;
            int32_t count = rest;

            do {
                uint8_t first = *(uint8_t *)pixel;
                uint8_t second = *(uint8_t *)(pixel + 1);
                uint8_t third = *(uint8_t *)(pixel + 2);
                uint8_t new_first = *(uint8_t *)(table + first);
                uint8_t new_second = *(uint8_t *)(table + second);
                uint8_t new_third = *(uint8_t *)(table + third);

                *(uint8_t *)(pixel + 1) = new_second;
                *(uint8_t *)(pixel + 2) = new_third;
                *(uint8_t *)pixel = new_first;

                pixel += 3;
                count--;
            } while (count != 0);
        }

        row += stride;
        rows--;
    } while (rows != 0);

    return 0;
}
