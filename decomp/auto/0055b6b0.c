#include "../types/surface.h"

/* one of four ways of drawing src onto dst, all or the part in rect */
/* the part of the original's frame this uses */
typedef struct BarFrame {
    int32_t unused_00;
    int32_t width;
    int32_t noise_row;
    int32_t height;
    int32_t top;
    int32_t bar_width;
    int32_t rect[4];
    int32_t unused_28;
    int32_t x;
} BarFrame;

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

/* Opens src over dst in 16 pixel wide bars that grow downward, each column starting at a random time */
GAME_FN(0x55b6b0, CDECLCALL, uint32_t, Wipe_RandomBars,
        (uint32_t dst, uint32_t src, uint32_t offset_x, uint32_t offset_y, int32_t progress, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3)
        return DrawPart(mode, (void *)dst, (void *)src, offset_x, offset_y, 0, extra, last);

    BarFrame *frame = (BarFrame *)guest_frame();
    VCALL(src, SURFACE_GET_SIZE, &frame->width, &frame->height);
    CALL(Wipe_EnsureTables);

    int32_t height = frame->height;
    frame->top = 0;
    if (height <= 0)
        return 0;

    int32_t width = frame->width;
    frame->noise_row = 0;
    for (;;) {
        frame->x = 0;
        if (width > 0) {
            int32_t x = 0;
            do {
                int32_t noise_row = frame->noise_row;
                frame->bar_width = noise_row;
                uint32_t noise = ((uint8_t *)Wipe_Noise)[((uint32_t)(x >> 3) + noise_row) & 0xff];
                int32_t size = (int32_t)((uint32_t)((int32_t)((noise >> 1) + progress) >> 3) - 16);
                if (size > 0) {
                    if (size > 16)
                        size = 16;
                    int32_t top = frame->top;
                    frame->bar_width = 16;
                    int32_t left = x < 0 ? 0 : x;
                    if (frame->noise_row < 0)
                        top = 0;
                    int32_t bar_width = left + 16 <= width ? frame->bar_width : width - left;
                    int32_t bottom = top + size <= height ? top + size : height;
                    WIN32(SetRect, frame->rect, left, top, bar_width + left, bottom);
                    if (mode <= 3)
                        DrawPart(mode, (void *)dst, (void *)src, left + offset_x, top - size + offset_y + 16,
                                 frame->rect, extra, last);
                }
                width = frame->width;
                x = frame->x + 16;
                frame->x = x;
            } while (x < width);
        }

        int32_t next_top = frame->top + 16;
        int32_t next_row = frame->noise_row + 0xd0;
        height = frame->height;
        frame->top = next_top;
        frame->noise_row = next_row;
        if (!(next_top < height))
            break;
    }
    return 0;
}
