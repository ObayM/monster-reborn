#include "../decomp.h"

static uint32_t BlendPixel_4f76b0(uint32_t old, uint32_t color)
{
    uint32_t a = ~old;
    uint32_t b = a;

    a ^= color;
    a &= 0x00fefefeu;
    b &= color;
    a += b * 2u;
    a >>= 8;
    a &= 0x00010101u;
    a += 0x007f7f7fu;
    a ^= 0x007f7f7fu;

    b = a;
    a |= color;
    b |= old;
    return b - a;
}

/* blends a clipped rectangle of 32-bit pixels with one color value */
GAME_FN(0x4f76b0, CDECLCALL, uint32_t, Rect_BlendPixels_4f76b0,
        (uint32_t unused, uint8_t *ctx, uint32_t color, int32_t *in_rect))
{
    uint8_t *frame;
    int32_t *clip;
    uint32_t ret;
    int32_t *clipped;
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    int32_t stride;
    uint32_t base;
    uint32_t width;
    uint32_t rem;
    uint32_t blocks_bits;
    int32_t blocks;
    uint32_t rows;
    uint32_t row_addr;

    (void)unused;

    frame = (uint8_t *)guest_frame();
    clip = (int32_t *)(frame + 0x18);
    clip[0] = 0;
    clip[1] = 0;
    clip[2] = 0;
    clip[3] = 0;

    ret = CALL_THIS(0x496c10, ctx, clip, in_rect);
    clipped = (int32_t *)(uintptr_t)ret;

    left = clipped[0];
    stride = FIELD(int32_t, ctx, 0x08);
    base = FIELD(uint32_t, ctx, 0x04);
    FIELD(int32_t, frame, 0x14) = stride;

    top = clipped[1];
    right = clipped[2];
    width = (uint32_t)right - (uint32_t)left;
    bottom = clipped[3];

    rem = width & 7u;
    blocks_bits = width >> 3;
    if (width & 0x80000000u)
        blocks_bits |= 0xE0000000u;
    blocks = (int32_t)blocks_bits;
    FIELD(uint32_t, frame, 0x10) = rem;

    if (top >= bottom)
        return 0;

    rows = (uint32_t)bottom - (uint32_t)top;
    FIELD(uint32_t, frame, 0x30) = rows;

    row_addr = base + (uint32_t)top * (uint32_t)stride + (uint32_t)left * 4u;
    FIELD(uint32_t, frame, 0x38) = row_addr;

    do {
        uint32_t addr = row_addr;
        int32_t rem_now;

        if (blocks > 0) {
            int32_t nblocks = blocks;
            do {
                int32_t i;
                for (i = 0; i < 8; ++i) {
                    uint32_t *p = (uint32_t *)(uintptr_t)(addr + (uint32_t)i * 4u);
                    *p = BlendPixel_4f76b0(*p, color);
                }
                addr += 0x20u;
            } while (--nblocks != 0);
        }

        rem_now = FIELD(int32_t, frame, 0x10);
        if (rem_now > 0) {
            uint32_t n = (uint32_t)rem_now;
            do {
                uint32_t *p = (uint32_t *)(uintptr_t)addr;
                *p = BlendPixel_4f76b0(*p, color);
                addr += 4u;
            } while (--n != 0);
        }

        row_addr = FIELD(uint32_t, frame, 0x38);
        row_addr += FIELD(uint32_t, frame, 0x14);
        rows = FIELD(uint32_t, frame, 0x30);
        --rows;
        FIELD(uint32_t, frame, 0x38) = row_addr;
        FIELD(uint32_t, frame, 0x30) = rows;
    } while (rows != 0);

    return 0;
}
