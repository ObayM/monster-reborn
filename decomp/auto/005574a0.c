#include "../types/std.h"

static uint32_t Sar16(uint32_t x) {
    return (x & 0x80000000u) ? ~((~x) >> 16) : (x >> 16);
}

/* the frame slots this function uses: the surface fills in width and height, each scanline draws through one rectangle */
struct SwayFrame {
    uint32_t unused;   /* 0x00 */
    uint32_t height;   /* 0x04 */
    uint32_t width;    /* 0x08 */
    uint32_t rect[4];  /* 0x0c */
    uint32_t pad[4];   /* 0x1c */
    uint32_t bottom;   /* 0x2c */
    uint32_t row;      /* 0x30  index of the scanline being drawn */
};

/* draws scanlines of a source region using the selected alpha/blend mode */
GAME_FN(0x5574a0, CDECLCALL, uint32_t, Wipe_SwayRows3,
        (void *dst, void *src, uint32_t x, uint32_t y, int32_t alpha, uint32_t mode,
         uint32_t arg7, uint32_t arg8))
{
    struct SwayFrame *frame = (struct SwayFrame *)guest_frame();

    if (alpha <= 0) return 0;

    /* an opaque source with one of the plain modes draws in a single call */
    if (alpha >= 256 && mode <= 3) {
        switch (mode) {
        case 0: return VCALL(dst, 0x0c, src, x, y, 0u, 0u, arg8);
        case 1: return VCALL(dst, 0x08, src, x, y, 0u, 0u, arg8);
        case 2: return VCALL(dst, 0x20, src, x, y, arg7, 0u, 0u, arg8);
        case 3: return VCALL(dst, 0x4c, src, x, y, 0u, 0u, arg8);
        }
    }

    /* the source reports its size */
    VCALL(src, 0x38, &frame->width, &frame->height);

    uint8_t flags = GAME_VAR(uint8_t, 0x00a52ec9);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0x00a52ec9) = flags | 1;
        CALL(Cosines_Init, (void *)(uintptr_t)0x00a52ec8);
        CALL(Exit_Register, AT_Cosines_Destruct4);
    }

    frame->row = 0;
    if ((int32_t)frame->height <= 0) return 0;

    uint32_t phase = 0xffffff00u;
    frame->bottom = 1u - y;

    for (;;) {
        WIN32(SetRect, frame->rect, 0u, frame->row, frame->width, frame->bottom + y);

        if (mode <= 3) {
            uint32_t sway = Sar16(Math_Cosines[phase & 0x1ff] * (255u - alpha));
            switch (mode) {
            case 0: VCALL(dst, 0x0c, src, x + sway, y, frame->rect, 0u, arg8); break;
            case 1: VCALL(dst, 0x08, src, x + sway, y, frame->rect, 0u, arg8); break;
            case 2: VCALL(dst, 0x20, src, x + sway, y, arg7, frame->rect, 0u, arg8); break;
            case 3: VCALL(dst, 0x4c, src, x + sway, y, frame->rect, 0u, arg8); break;
            }
        }

        uint32_t nextRow = frame->row + 1;
        int32_t height = frame->height;
        y += 1;
        phase += 8;
        frame->row = nextRow;
        if ((int32_t)nextRow >= height) break;
    }

    return 0;
}
