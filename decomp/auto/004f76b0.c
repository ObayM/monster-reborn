#include "../types/surface.h"

/* darkens one pixel: subtracts color from each 8-bit channel, saturating at zero */
static uint32_t BlendPixel_4f76b0(uint32_t pixel, uint32_t color)
{
    uint32_t mixed = ~pixel;
    uint32_t borrow = mixed;

    mixed = (mixed ^ color) & 0x00fefefeu;
    borrow = (borrow & color) * 2u;
    mixed = ((mixed + borrow) >> 8) & 0x00010101u;
    mixed = (mixed + 0x007f7f7fu) ^ 0x007f7f7fu;

    return (pixel | mixed) - (color | mixed);
}

/* darkens a clipped rectangle of a 32-bit surface by subtracting one color from every pixel.
 * The blitter is handed the surface from its ready field on, so the pixels and pitch sit just past it */
GAME_FN(0x4f76b0, CDECLCALL, uint32_t, Surface_DarkenRect32,
        (uint32_t unused, uint8_t *ctx, uint32_t color, int32_t *in_rect))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *clip = (int32_t *)(frame + 0x18);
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
    FIELD(int32_t, frame, 0x14) = pitch;

    int32_t top = clipped[1];
    int32_t right = clipped[2];
    int32_t bottom = clipped[3];
    uint32_t width = (uint32_t)right - (uint32_t)left;
    uint32_t tail = width & 7u;
    uint32_t blocks_bits = width >> 3;
    if (width & 0x80000000u)
        blocks_bits |= 0xE0000000u;
    int32_t block_count = (int32_t)blocks_bits;
    FIELD(uint32_t, frame, 0x10) = tail;

    if (top >= bottom)
        return 0;

    uint32_t rows = (uint32_t)bottom - (uint32_t)top;
    FIELD(uint32_t, frame, 0x30) = rows;

    uint32_t row_addr = pixels + (uint32_t)top * (uint32_t)pitch + (uint32_t)left * 4u;
    FIELD(uint32_t, frame, 0x38) = row_addr;

    do {
        uint32_t addr = row_addr;

        for (int32_t block = 0; block < block_count; ++block) {
            for (int i = 0; i < 8; ++i) {
                uint32_t *pixel = (uint32_t *)(uintptr_t)(addr + (uint32_t)i * 4u);
                *pixel = BlendPixel_4f76b0(*pixel, color);
            }
            addr += 0x20u;
        }

        int32_t tail_now = FIELD(int32_t, frame, 0x10);
        for (int32_t i = 0; i < tail_now; ++i) {
            uint32_t *pixel = (uint32_t *)(uintptr_t)addr;
            *pixel = BlendPixel_4f76b0(*pixel, color);
            addr += 4u;
        }

        row_addr = FIELD(uint32_t, frame, 0x38) + FIELD(uint32_t, frame, 0x14);
        rows = FIELD(uint32_t, frame, 0x30) - 1;
        FIELD(uint32_t, frame, 0x38) = row_addr;
        FIELD(uint32_t, frame, 0x30) = rows;
    } while (rows != 0);

    return 0;
}
