#include "../types/surface.h"

/* arithmetic shift right by 8, written without relying on >> of a negative value */
static int32_t Sar8(int32_t v) {
    if (v >= 0) {
        return (int32_t)((uint32_t)v >> 8);
    }
    return (int32_t)~((uint32_t)(~v) >> 8);
}

/* the part of the original's frame this uses */
typedef struct ScatterFrame {
    int32_t unused_00;
    int32_t top;
    int32_t height;
    int32_t speck_width;
    int32_t width;
    int32_t speck_height;
    int32_t rect[4];
    int32_t unused_28[5];
    int32_t left;
} ScatterFrame;

/* one of four ways of drawing src onto dst, all or the part in rect */
static inline uint32_t DrawPart(uint32_t mode, void *dst, void *src, int32_t x, int32_t y, int32_t *rect,
                                uint32_t extra, uint32_t last) {
    switch (mode) {
    case 0:
        return VCALL(dst, SURFACE_DRAW, src, x, y, rect, 0, last);
    case 1:
        return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, rect, 0, last);
    case 2:
        return VCALL(dst, 0x20, src, x, y, extra, rect, 0, last);
    case 3:
        return VCALL(dst, 0x4c, src, x, y, rect, 0, last);
    }
    return 0;
}

/* Draws src in 4x2 specks, each thrown off its place by random amounts that shrink as progress grows */
GAME_FN(0x558c20, CDECLCALL, uint32_t, Wipe_Scatter,
        (void *dst, void *src, int32_t offset_x, int32_t offset_y, int32_t progress, uint32_t mode, uint32_t extra,
         uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3)
        return DrawPart(mode, dst, src, offset_x, offset_y, 0, extra, last);

    ScatterFrame *frame = (ScatterFrame *)guest_frame();

    VCALL(src, SURFACE_GET_SIZE, &frame->width, &frame->height);
    CALL(Wipe_EnsureTables);

    int32_t width = frame->width;
    int32_t height = frame->height;
    int32_t span = (int32_t)((uint32_t)width + (uint32_t)height);
    int32_t spread = span - Sar8((int32_t)((uint32_t)span * (uint32_t)progress));

    for (int32_t y = 0; y < height; y += 2) {
        for (int32_t x = 0; x < width; x += 4) {
            frame->speck_width = 4;
            frame->speck_height = 2;
            frame->left = x;
            frame->top = y;

            int32_t left = x;
            int32_t top = y;
            if (left < 0) {
                left = 0;
                frame->left = 0;
            }
            if (top < 0) {
                top = 0;
                frame->top = 0;
            }

            if (left + 4 > width)
                frame->speck_width = width - left;

            int32_t speck_height = top + 2 > height ? height - top : frame->speck_height;
            int32_t right = frame->speck_width + left;
            int32_t bottom = speck_height + top;

            WIN32(SetRect, frame->rect, left, top, right, bottom);

            if (mode <= 3) {
                uint8_t *noise = (uint8_t *)(uintptr_t)Wipe_Noise;
                uint32_t at = (uint32_t)x + (uint32_t)y;

                int32_t to_y = (int32_t)((uint32_t)Sar8((int32_t)((uint32_t)noise[(at + 1) & 0xff] * (uint32_t)spread)) +
                                          (uint32_t)top + (uint32_t)offset_y);
                int32_t to_x = (int32_t)((uint32_t)Sar8((int32_t)((uint32_t)noise[at & 0xff] * (uint32_t)spread)) +
                                          (uint32_t)left + (uint32_t)offset_x);

                DrawPart(mode, dst, src, to_x, to_y, frame->rect, extra, last);
            }
        }
    }

    return 0;
}
