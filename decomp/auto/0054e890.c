#include "../pictures.h"
#include "../types/surface.h"

/* the frame from its scratch slots up to the arguments */
typedef struct JitterFrame {
    int32_t unused_00;
    int32_t height;
    int32_t spread;
    int32_t half;
    int32_t width;
    int32_t rect[4];
    int32_t unused_24;
    uint32_t dst;
    uint32_t src;
    int32_t offset_x;
    int32_t offset_y;   /* then 1 - offset_y */
    int32_t progress;   /* then the row */
    uint32_t mode;
    uint32_t extra;
    uint32_t last;
} JitterFrame;

/* Draws src row by row, each pushed sideways by a random amount that shrinks as progress grows */
GAME_FN(0x54e890, CDECLCALL, uint32_t, Wipe_JitterRows,
        (uint32_t dst_arg, uint32_t src_arg, int32_t x_arg, int32_t y_arg, int32_t progress_arg, int32_t mode_arg,
         uint32_t extra_arg, uint32_t last_arg)) {
    JitterFrame *frame = (JitterFrame *)guest_frame();

    int32_t progress = frame->progress;
    if (progress <= 0)
        return 0;

    uint32_t mode_now = frame->mode;
    if (progress >= 0x100 && mode_now <= 3) {
        uint32_t dst = frame->dst;
        uint32_t src = frame->src;
        int32_t x = frame->offset_x;
        int32_t y = frame->offset_y;
        uint32_t extra = frame->extra;
        uint32_t last = frame->last;
        switch (mode_now) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, src, x, y, 0, 0, last);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, 0, 0, last);
        case 2:
            return VCALL(dst, 0x20, src, x, y, extra, 0, 0, last);
        case 3:
            return VCALL(dst, 0x4c, src, x, y, 0, 0, last);
        }
    }

    uint32_t picture = frame->src;
    VCALL(picture, SURFACE_GET_SIZE, &frame->width, &frame->height);

    int32_t height = frame->height;
    frame->progress = 0;
    if (height <= 0)
        return 0;

    uint32_t dst = frame->dst;
    int32_t y = frame->offset_y;
    int32_t spread = 0x100 - progress;
    frame->spread = spread;
    frame->half = spread >> 1;
    frame->offset_y = 1 - y;

    for (;;) {
        int32_t divisor = frame->spread;
        int32_t rest = (int32_t)CALL(Rand_Next) % divisor;
        int32_t jitter = rest - frame->half;

        int32_t bottom = frame->offset_y + y;
        WIN32(SetRect, frame->rect, 0, frame->progress, frame->width, bottom);

        uint32_t mode = frame->mode;
        if (mode <= 3) {
            int32_t x = jitter + frame->offset_x;
            uint32_t last = frame->last;
            uint32_t extra = frame->extra;
            uint32_t src = frame->src;
            switch (mode) {
            case 0:
                VCALL(dst, SURFACE_DRAW, src, x, y, frame->rect, 0, last);
                break;
            case 1:
                VCALL(dst, SURFACE_COPY_KEYED, src, x, y, frame->rect, 0, last);
                break;
            case 2:
                VCALL(dst, 0x20, src, x, y, extra, frame->rect, 0, last);
                break;
            case 3:
                VCALL(dst, 0x4c, src, x, y, frame->rect, 0, last);
                break;
            }
        }

        int32_t next = frame->progress + 1;
        y++;
        frame->progress = next;
        if (!(next < frame->height))
            break;
    }
    return 0;
}
