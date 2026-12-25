#include "../types/surface.h"

/* the part of the original's frame this uses */
typedef struct DarkenFrame {
    int32_t unused_00[4];
    int32_t rest;
    int32_t pitch;
    int32_t clip[4];
    int32_t unused_28[2];
    uint32_t rows;
    int32_t unused_34;
    uint32_t row;
} DarkenFrame;

/* takes color away from each channel of the pixel, stopping at zero */
static inline uint32_t Darken(uint32_t pixel, uint32_t color) {
    uint32_t inverted = ~pixel;
    uint32_t sum = ((inverted ^ color) & 0xfefefe) + (inverted & color) * 2;
    uint32_t carry = (sum >> 8) & 0x10101;
    uint32_t full = (carry + 0x7f7f7f) ^ 0x7f7f7f;
    return (pixel | full) - (color | full);
}

/* darkens a clipped rectangle of a 32-bit surface by subtracting one color from every pixel.
 * The blitter is handed the surface from its ready field on, so the pixels and pitch sit just past it */
GAME_FN(0x4f76b0, CDECLCALL, uint32_t, Surface_DarkenRect32,
        (uint32_t unused, uint8_t *ctx, uint32_t color, int32_t *in_rect))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    DarkenFrame *slots = (DarkenFrame *)frame;
    int32_t *clip = slots->clip;
    Surface *surface = (Surface *)(ctx - offsetof(Surface, ready));

    (void)unused;

    clip[0] = 0;
    clip[1] = 0;
    clip[2] = 0;
    clip[3] = 0;

    int32_t *clipped = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, ctx, clip, in_rect);
    int32_t left = clipped[0];
    int32_t pitch = surface->pitch;
    uint32_t pixels = (uint32_t)(uintptr_t)surface->pixels;
    slots->pitch = pitch;

    int32_t top = clipped[1];
    int32_t right = clipped[2];
    int32_t bottom = clipped[3];
    uint32_t width = (uint32_t)right - (uint32_t)left;
    uint32_t tail = width & 7u;
    uint32_t blocks_bits = width >> 3;
    if (width & 0x80000000u)
        blocks_bits |= 0xE0000000u;
    int32_t block_count = (int32_t)blocks_bits;
    slots->rest = tail;

    if (top >= bottom)
        return 0;

    uint32_t rows = (uint32_t)bottom - (uint32_t)top;
    slots->rows = rows;

    uint32_t row_addr = pixels + (uint32_t)top * (uint32_t)pitch + (uint32_t)left * 4u;
    slots->row = row_addr;

    do {
        uint32_t addr = row_addr;

        for (int32_t block = 0; block < block_count; ++block) {
            for (int i = 0; i < 8; ++i) {
                uint32_t *pixel = (uint32_t *)(uintptr_t)(addr + (uint32_t)i * 4u);
                *pixel = Darken(*pixel, color);
            }
            addr += 0x20u;
        }

        int32_t tail_now = slots->rest;
        for (int32_t i = 0; i < tail_now; ++i) {
            uint32_t *pixel = (uint32_t *)(uintptr_t)addr;
            *pixel = Darken(*pixel, color);
            addr += 4u;
        }

        row_addr = slots->row + slots->pitch;
        rows = slots->rows - 1;
        slots->row = row_addr;
        slots->rows = rows;
    } while (rows != 0);

    return 0;
}
