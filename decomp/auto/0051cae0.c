#include "../decomp.h"

/* Remaps the three low bytes of every 32-bit pixel inside a clamped rect through a 256-byte
   palette table at Pixel_MulTable + index*256, and zeroes the high byte of each pixel. */
typedef struct PixelBuf PixelBuf;
struct PixelBuf {
    uint32_t unknown; /* 0x00 */
    uint8_t *pixels;  /* 0x04 */
    int32_t stride;   /* 0x08 */
};
_Static_assert(offsetof(PixelBuf, pixels) == 4 && offsetof(PixelBuf, stride) == 8, "PixelBuf");

static uint8_t MulTable_Lookup(uint32_t tableOffset, uint8_t value)
{
    return *(const uint8_t *)(uintptr_t)(ADDR(Pixel_MulTable) + tableOffset + (uint32_t)value);
}

static void MulTable_Pixel(uint8_t *pixel, uint32_t tableOffset)
{
    uint8_t remapped;
    remapped = MulTable_Lookup(tableOffset, pixel[0]);
    pixel[0] = remapped;
    remapped = MulTable_Lookup(tableOffset, pixel[1]);
    pixel[1] = remapped;
    remapped = MulTable_Lookup(tableOffset, pixel[2]);
    pixel[3] = 0;
    pixel[2] = remapped;
}

GAME_FN(0x51cae0, CDECLCALL, uint32_t, Surface_FadeRectBgr32,
        (uint32_t unused, PixelBuf *surf, int32_t palette, int32_t *inRect))
{
    int32_t clampedRect[4];
    uint32_t clipped = CALL(Canvas_ClipRect, (uint8_t *)surf, (int32_t *)clampedRect, inRect);
    int32_t *rect = (int32_t *)(uintptr_t)clipped;
    int32_t left = rect[0];
    int32_t stride = surf->stride;
    uint8_t *pixels = surf->pixels;
    int32_t top = rect[1];
    int32_t width = rect[2] - left;
    int32_t bottom = rect[3];
    int32_t blocks = width >> 3;
    int32_t leftover = width & 7;
    uint32_t tableOffset;
    int32_t rows;
    uint8_t *row;

    if (top >= bottom)
        return 0;

    tableOffset = (uint32_t)palette << 8;
    rows = bottom - top;
    row = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)pixels
                                 + (uint32_t)top * (uint32_t)stride
                                 + (uint32_t)left * 4u);
    do {
        uint8_t *pixel = row;
        int32_t block, i;
        for (block = blocks; block > 0; --block) {
            for (i = 0; i < 8; ++i) {
                MulTable_Pixel(pixel + i * 4, tableOffset);
            }
            pixel += 32;
        }
        for (i = leftover; i > 0; --i) {
            MulTable_Pixel(pixel, tableOffset);
            pixel += 4;
        }
        row = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)row + (uint32_t)stride);
        --rows;
    } while (rows != 0);
    return 0;
}
