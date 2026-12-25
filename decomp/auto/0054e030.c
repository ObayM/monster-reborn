#include "../types/surface.h"

/* the frame from the rectangle up to the arguments */
typedef struct FlipFrame {
    int32_t rect[4];
    uint32_t unused_10;
    uint32_t dst;
    int32_t src;        /* the measuring call writes the height here */
    uint32_t x;
    uint32_t y;
    int32_t progress;   /* the measuring call writes the width here */
    uint32_t mode;
    uint32_t extra;
    int32_t last;       /* then the next row */
} FlipFrame;

/* Draws src onto dst upside down, one row at a time */
GAME_FN(0x54e030, CDECLCALL, uint32_t, Wipe_FlipRows,
        (uint32_t dst_arg, uint32_t src_arg, uint32_t x_arg, uint32_t y_arg, int32_t progress, uint32_t mode_arg,
         uint32_t extra_arg, uint32_t last)) {
    FlipFrame *frame = (FlipFrame *)guest_frame();

    if (frame->progress <= 0)
        return 0;

    if (frame->progress >= 0x100 && frame->mode <= 3) {
        uint32_t dst = frame->dst;
        uint32_t image = frame->src;
        uint32_t x = frame->x;
        uint32_t y = frame->y;
        uint32_t extra = frame->extra;
        uint32_t flags = frame->last;

        switch (frame->mode) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, image, x, y, 0, 0, flags);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, image, x, y, 0, 0, flags);
        case 2:
            return VCALL(dst, 0x20, image, x, y, extra, 0, 0, flags);
        default:
            return VCALL(dst, 0x4c, image, x, y, 0, 0, flags);
        }
    }

    uint32_t image = frame->src;
    VCALL(image, SURFACE_GET_SIZE, &frame->progress, &frame->src);

    int32_t height = frame->src;
    if (height <= 0)
        return 0;

    uint32_t dst = frame->dst;
    uint32_t flags = frame->last;
    int32_t y = 0;
    do {
        int32_t next = y + 1;
        frame->last = next;
        WIN32(SetRect, frame->rect, 0, y, frame->progress, next);

        uint32_t mode = frame->mode;
        uint32_t x = frame->x;
        uint32_t to_y = frame->y;
        uint32_t extra = frame->extra;
        uint32_t row = (uint32_t)frame->src - (uint32_t)y + to_y - 1;

        switch (mode) {
        case 0:
            VCALL(dst, SURFACE_DRAW, image, x, row, frame->rect, 0, flags);
            break;
        case 1:
            VCALL(dst, SURFACE_COPY_KEYED, image, x, row, frame->rect, 0, flags);
            break;
        case 2:
            VCALL(dst, 0x20, image, x, row, extra, frame->rect, 0, flags);
            break;
        case 3:
            VCALL(dst, 0x4c, image, x, row, frame->rect, 0, flags);
            break;
        }

        y = frame->last;
        height = frame->src;
    } while (y < height);

    return 0;
}
