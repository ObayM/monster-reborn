#include "../decomp.h"

/* Fills the clamped region of a 4-byte-stride surface with step-sized blocks, replicating each block's top-left 3-byte pixel value. */
GAME_FN(0x4e6800, CDECLCALL, int32_t, Surface_MosaicRect24In32,
        (uint32_t unused_param, uint8_t *surface, int32_t step, int32_t *in_rect))
{
    int32_t out_rect[4];
    int32_t *clamped = (int32_t *)(uint32_t)CALL(Canvas_ClipRect, surface, out_rect, in_rect);
    int32_t pitch = FIELD(int32_t, surface, 8);
    uint8_t *pixels = FIELD(uint8_t *, surface, 4);
    int32_t left = clamped[0];
    int32_t top = clamped[1];
    int32_t right = clamped[2];
    int32_t bottom = clamped[3];

    if (top >= bottom) {
        return 0;
    }

    uint32_t row_offset = (uint32_t)top * (uint32_t)pitch;
    uint32_t pitch_step = (uint32_t)pitch * (uint32_t)step;
    int32_t rows_left = (int32_t)((uint32_t)bottom - (uint32_t)top);
    int32_t y = top;

    for (;;) {
        y = (int32_t)((uint32_t)y + (uint32_t)step);

        int32_t block_height = rows_left;
        if (y <= bottom) {
            block_height = step;
        }

        if (left < right) {
            int32_t x = left;
            uint32_t offset = row_offset + (uint32_t)left * 4u;
            uint8_t *block = pixels + offset;
            int32_t columns_left = (int32_t)((uint32_t)right - (uint32_t)left);

            for (;;) {
                x = (int32_t)((uint32_t)x + (uint32_t)step);

                int32_t block_width;
                if (x <= right) {
                    block_width = step;
                } else {
                    block_width = columns_left;
                }

                uint16_t color_low = *(uint16_t *)block;
                uint8_t color_high = *(uint8_t *)(block + 2);

                if (block_height > 0) {
                    int32_t rows = block_height;
                    uint8_t *row = block;
                    do {
                        if (block_width > 0) {
                            uint8_t *pixel = row;
                            int32_t count = block_width;
                            do {
                                *(uint16_t *)pixel = color_low;
                                *(uint8_t *)(pixel + 2) = color_high;
                                pixel = pixel + 4u;
                                count = count - 1;
                            } while (count != 0);
                        }
                        row = row + (uint32_t)pitch;
                        rows = rows - 1;
                    } while (rows != 0);
                }

                block = block + (uint32_t)step * 4u;
                columns_left = (int32_t)((uint32_t)columns_left - (uint32_t)step);

                if (x < right) {
                    continue;
                }
                break;
            }
        }

        rows_left = (int32_t)((uint32_t)rows_left - (uint32_t)step);
        row_offset = row_offset + pitch_step;

        if (y < bottom) {
            continue;
        }
        break;
    }

    return 0;
}
