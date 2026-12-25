#include "../types/surface.h"

/* the part of the original's frame this uses */
typedef struct SpeckFrame {
    int32_t y;
    int32_t width;
    int32_t scaled_y;
    int32_t block_width;
    int32_t rect[4];
    int32_t unused_20;
    int32_t x;
    int32_t height;     /* starts as the source surface */
} SpeckFrame;

/* one of four ways of drawing src onto dst, all or the part in rect */
static void DrawPart(uint32_t mode, uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t *rect,
                     uint32_t extra, uint32_t last) {
    switch (mode) {
    case 0:
        VCALL(dst, SURFACE_DRAW, src, x, y, rect, 0, last);
        break;
    case 1:
        VCALL(dst, SURFACE_COPY_KEYED, src, x, y, rect, 0, last);
        break;
    case 2:
        VCALL(dst, 0x20, src, x, y, extra, rect, 0, last);
        break;
    case 3:
        VCALL(dst, 0x4c, src, x, y, rect, 0, last);
        break;
    }
}

/* Draws random 4x2 specks of src over dst, more of them the further down and the later */
GAME_FN(0x54f410, CDECLCALL, uint32_t, Wipe_SpecksFromBottom,
        (uint32_t dst, uint32_t src, int32_t offset_x, int32_t offset_y, int32_t progress, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100) {
        switch (mode) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, src, offset_x, offset_y, 0, 0, last);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, src, offset_x, offset_y, 0, 0, last);
        case 2:
            return VCALL(dst, 0x20, src, offset_x, offset_y, extra, 0, 0, last);
        case 3:
            return VCALL(dst, 0x4c, src, offset_x, offset_y, 0, 0, last);
        }
    }

    SpeckFrame *frame = (SpeckFrame *)guest_frame();
    frame->width = 0;
    frame->scaled_y = 0;
    frame->height = src;
    VCALL(src, SURFACE_GET_SIZE, &frame->width, &frame->height);
    int32_t height = frame->height;
    frame->y = 0;
    if (height <= 0)
        return 0;
    int32_t width = frame->width;

    for (int32_t y = 0; y < height;) {
        frame->x = 0;
        if (width > 0) {
            frame->scaled_y = y << 8;
            for (int32_t x = 0; x < width;) {
                int32_t roll = CALL(Rand_Next) & 0xff;
                if (roll <= frame->scaled_y / height + (progress * 2 - 0x100)) {
                    frame->block_width = 4;
                    int32_t left = x < 0 ? 0 : x;
                    int32_t top = y < 0 ? 0 : y;
                    int32_t block_width = left + 4 <= width ? 4 : width - left;
                    int32_t block_height = top + 2 <= height ? 2 : height - top;
                    WIN32(SetRect, frame->rect, left, top, left + block_width, top + block_height);
                    if (mode <= 3) {
                        int32_t to_x = left + offset_x;
                        int32_t to_y = top + offset_y;
                        DrawPart(mode, dst, src, to_x, to_y, frame->rect, extra, last);
                    }
                }
                x += 4;
                frame->x = x;
            }
        }
        y += 2;
        frame->y = y;
    }
    return 0;
}
