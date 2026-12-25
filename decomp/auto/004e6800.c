#include "../decomp.h"

/* Fills the clamped region of a 4-byte-stride surface with step-sized blocks, replicating each block's top-left 3-byte pixel value. */
GAME_FN(0x4e6800, CDECLCALL, int32_t, Surface_MosaicRect24In32,
        (uint32_t unused_param, uint8_t *surface, int32_t step, int32_t *in_rect))
{
    int32_t out_rect[4];
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, surface, out_rect, in_rect);
    int32_t pitch = FIELD(int32_t, surface, 8);
    uint8_t *pixels = FIELD(uint8_t *, surface, 4);
    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];

    if (top >= bottom) {
        return 0;
    }

    int32_t row_offset = top * pitch;
    int32_t pitch_step = pitch * step;
    int32_t rows_left = bottom - top;
    int32_t y = top;

    for (;;) {
        y += step;

        int32_t block_height = rows_left;
        if (y <= bottom) {
            block_height = step;
        }

        if (left < right) {
            int32_t x = left;
            uint8_t *block = pixels + row_offset + left * 4;
            int32_t columns_left = right - left;

            for (;;) {
                x += step;

                int32_t block_width = columns_left;
                if (x <= right) {
                    block_width = step;
                }

                uint16_t color_low = *(uint16_t *)block;
                uint8_t color_high = block[2];

                if (block_height > 0) {
                    uint8_t *row = block;
                    int32_t rows = block_height;
                    do {
                        if (block_width > 0) {
                            uint8_t *pixel = row;
                            int32_t count = block_width;
                            do {
                                *(uint16_t *)pixel = color_low;
                                pixel[2] = color_high;
                                pixel += 4;
                                count--;
                            } while (count != 0);
                        }
                        row += pitch;
                        rows--;
                    } while (rows != 0);
                }

                block += step * 4;
                columns_left -= step;

                if (x < right) {
                    continue;
                }
                break;
            }
        }

        rows_left -= step;
        row_offset += pitch_step;

        if (y < bottom) {
            continue;
        }
        break;
    }

    return 0;
}
