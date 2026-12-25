#include "../decomp.h"

/* the pixel buffer the drawing routines are handed, a Surface from 0x0c on */
typedef struct LockedPixels {
    uint8_t ready;
    uint8_t *pixels;
    int32_t pitch;
} LockedPixels;

static void FillBlock(uint32_t corner, int32_t width, int32_t height, int32_t pitch, uint8_t c0, uint8_t c1,
                      uint8_t c2) {
    if (height > 0) {
        uint32_t row = corner;
        int32_t rows = height;
        do {
            if (width > 0) {
                uint32_t dst = row;
                int32_t cols = width;
                do {
                    uint8_t *pixel = (uint8_t *)dst;
                    pixel[1] = c1;
                    pixel[0] = c0;
                    pixel[2] = c2;
                    dst += 3;
                } while (--cols != 0);
            }
            row += pitch;
        } while (--rows != 0);
    }
}

/* Fills step-spaced blocks of a 24-bit surface with the color at each block's origin. */
GAME_FN(0x4e6520, CDECLCALL, uint32_t, Surface_MosaicRect24,
        (uint32_t unused, LockedPixels *surface, int32_t step, int32_t *area)) {
    int32_t clipped[4];
    int32_t *bounds = (int32_t *)CALL(Canvas_ClipRect, surface, clipped, area);
    int32_t pitch = surface->pitch;
    int32_t left = bounds[0], top = bounds[1], right = bounds[2], bottom = bounds[3];
    uint32_t pixels = (uint32_t)surface->pixels;

    uint32_t row_offset = top * pitch;
    int32_t height_left = bottom - top;
    for (int32_t y = top; y < bottom; y += step) {
        int32_t block_h = y + step <= bottom ? step : height_left;
        int32_t width_left = right - left;
        uint32_t corner = pixels + row_offset + left * 3;
        for (int32_t x = left; x < right; x += step) {
            int32_t block_w = x + step <= right ? step : width_left;
            uint8_t *pixel = (uint8_t *)corner;
            uint8_t c1 = pixel[1];
            uint8_t c0 = pixel[0];
            uint8_t c2 = pixel[2];
            FillBlock(corner, block_w, block_h, pitch, c0, c1, c2);
            width_left -= step;
            corner += step * 3;
        }
        height_left -= step;
        row_offset += pitch * step;
    }
    return 0;
}
