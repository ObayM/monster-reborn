#include "../types/std.h"

/* the scratch frame Wipe_SwayRows2 fills in on its own stack: the surface's size and the clip rect */
struct SwayFrame {
    int32_t rows;        /* 0x00 how many scanlines to draw */
    uint32_t row_bias;   /* 0x04 1 - y_offset, so bias + (row + y_offset) lands on the bottom edge */
    uint32_t width;      /* 0x08 */
    uint8_t rect[0x10];  /* 0x0c the RECT SetRect fills in for each scanline */
};

/* arithmetic right shift by 16 of a 32-bit value, as the original wrote it out */
static int32_t Sar16(uint32_t value) {
    if (value & 0x80000000u)
        return (int32_t)((value >> 16) | 0xffff0000u);
    return (int32_t)(value >> 16);
}

/* the sway ramp for this row (entries sit 0x20 bytes apart), faded by the remaining shade and added to the base */
static uint32_t ShadedArg(uint32_t row, uint32_t shade, uint32_t base) {
    int32_t ramp = FIELD(int32_t, (void *)(uintptr_t)ADDR(Math_Cosines), (uint32_t)((row & 0x3fu) << 5));
    uint32_t product = (uint32_t)ramp * (0xffu - shade);
    return (uint32_t)Sar16(product) + base;
}

/* draws one-pixel-high shaded scanlines from a source surface into a destination surface */
GAME_FN(0x5571f0, CDECLCALL, uint32_t, Wipe_SwayRows2,
        (void *dst, void *src, uint32_t base, uint32_t y_offset,
         uint32_t shade, uint32_t mode, void *clip, uint32_t flags))
{
    if ((int32_t)shade <= 0)
        return 0;

    /* no shading left: plain blits of the whole area */
    if ((int32_t)shade >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0: return VCALL(dst, 0x0c, src, base, y_offset, 0u, 0u, flags);
        case 1: return VCALL(dst, 0x08, src, base, y_offset, 0u, 0u, flags);
        case 2: return VCALL(dst, 0x20, src, base, y_offset, clip, 0u, 0u, flags);
        case 3: return VCALL(dst, 0x4c, src, base, y_offset, 0u, 0u, flags);
        }
        return 0;
    }

    struct SwayFrame *frame = (struct SwayFrame *)guest_frame();
    VCALL(src, 0x38, &frame->width, frame);

    if (!(Wipe_Cosines2Ready & 1)) {
        Wipe_Cosines2Ready |= 1;
        CALL(Cosines_Init, &Wipe_Cosines);
        CALL(Exit_Register, AT_Cosines_Destruct3);
    }

    if (frame->rows > 0) {
        frame->row_bias = 1u - y_offset;

        for (int32_t row = 0; row < frame->rows; row++) {
            uint32_t width = frame->width;
            uint32_t dst_y = (uint32_t)row + y_offset;
            uint32_t bottom = frame->row_bias + dst_y;

            WIN32(SetRect, frame->rect, 0u, (uint32_t)row, width, bottom);

            if (mode <= 3) {
                switch (mode) {
                case 0: {
                    uint32_t shaded = ShadedArg((uint32_t)row, shade, base);
                    VCALL(dst, 0x0c, src, shaded, dst_y, frame->rect, 0u, flags);
                    break;
                }
                case 1: {
                    uint32_t shaded = ShadedArg((uint32_t)row, shade, base);
                    VCALL(dst, 0x08, src, shaded, dst_y, frame->rect, 0u, flags);
                    break;
                }
                case 2: {
                    uint32_t shaded = ShadedArg((uint32_t)row, shade, base);
                    VCALL(dst, 0x20, src, shaded, dst_y, clip, frame->rect, 0u, flags);
                    break;
                }
                case 3: {
                    uint32_t shaded = ShadedArg((uint32_t)row, shade, base);
                    VCALL(dst, 0x4c, src, shaded, dst_y, frame->rect, 0u, flags);
                    break;
                }
                }
            }
        }
    }

    return 0;
}
