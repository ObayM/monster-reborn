#include "../pictures.h"
#include "../types/surface.h"

/* the original function's stack frame, so the slots stay at their original offsets */
typedef struct WipeFrame {
    uint8_t unused_00[8];
    int32_t shown;          /* 0x08 */
    int32_t remaining;      /* 0x0c */
    int32_t height;         /* 0x10 */
    int32_t columns;        /* 0x14  how many are open by now */
    int32_t strips;         /* 0x18 */
    int32_t rect[4];        /* 0x1c */
    uint8_t unused_2c[4];
    int32_t args[10];       /* 0x30  the arguments; args[0] receives the width, args[4] becomes the offset */
} WipeFrame;
_Static_assert(offsetof(WipeFrame, rect) == 0x1c && offsetof(WipeFrame, args) == 0x30, "WipeFrame");

/* x / 256, truncating toward zero the way a signed division rounds */
static int32_t Div256(uint32_t x) {
    if (x & 0x80000000u)
        x += 0xffu;
    return (int32_t)((x >> 8) | ((x & 0x80000000u) ? 0xff000000u : 0));
}

/* Strips of columns open one after another. */
GAME_FN(0x558600, CDECLCALL, uint32_t, Wipe_ColumnStripsRun,
        (uint32_t picture, uint32_t target, int32_t x, int32_t y, int32_t progress, uint32_t to_right,
         uint32_t mode, uint32_t extra, int32_t strip_width, uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(target, SURFACE_DRAW, picture, x, y, 0, 0, last);
        case 1:
            return VCALL(target, SURFACE_COPY_KEYED, picture, x, y, 0, 0, last);
        case 2:
            return VCALL(target, 0x20, picture, x, y, extra, 0, 0, last);
        case 3:
            return VCALL(target, 0x4c, picture, x, y, 0, 0, last);
        }
    }

    WipeFrame *frame = (WipeFrame *)guest_frame();
    frame->args[0] = picture;
    frame->args[1] = target;
    frame->args[2] = x;
    frame->args[3] = y;
    frame->args[4] = progress;
    frame->args[5] = to_right;
    frame->args[6] = mode;
    frame->args[7] = extra;
    frame->args[8] = strip_width;
    frame->args[9] = last;
    frame->height = 0;
    VCALL(picture, SURFACE_GET_SIZE, frame->args, &frame->height);
    int32_t width = frame->args[0];
    strip_width = frame->args[8];

    frame->rect[1] = 0;
    frame->shown = 0;
    int32_t strips = (width + strip_width + 1) / strip_width;
    frame->strips = strips;
    int32_t columns = Div256(((uint32_t)strips + (uint32_t)strip_width) * (uint32_t)progress);
    frame->columns = columns;
    frame->rect[3] = frame->height;
    if (strips <= 0)
        return 0;

    target = frame->args[1];
    y = frame->args[3];
    last = frame->args[9];
    frame->args[4] = 0;
    frame->remaining = columns;

    for (;;) {
        if (frame->shown >= columns)
            return 0;

        int32_t chunk = frame->remaining;
        if (chunk > strip_width)
            chunk = strip_width;
        int32_t offset = frame->args[4];
        frame->rect[0] = offset;

        int32_t left;
        int32_t right;
        if (frame->args[5] & 0xff) {
            right = offset + chunk;
            frame->rect[2] = right;
            left = offset;
        } else {
            right = width - offset;
            frame->rect[2] = right;
            left = right - chunk;
            frame->rect[0] = left;
        }
        if (right > width) {
            right = width - 1;
            frame->rect[2] = right;
        }
        if (left < 0) {
            left = 0;
            frame->rect[0] = left;
        }

        mode = frame->args[6];
        if (mode <= 3) {
            int32_t draw_x = left + frame->args[2];
            switch (mode) {
            case 0:
                VCALL(target, SURFACE_DRAW, picture, draw_x, y, frame->rect, 0, last);
                break;
            case 1:
                VCALL(target, SURFACE_COPY_KEYED, picture, draw_x, y, frame->rect, 0, last);
                break;
            case 2:
                VCALL(target, 0x20, picture, draw_x, y, frame->args[7], frame->rect, 0, last);
                break;
            case 3:
                VCALL(target, 0x4c, picture, draw_x, y, frame->rect, 0, last);
                break;
            }
        }

        frame->shown++;
        frame->remaining--;
        frame->args[4] += strip_width;
        if (frame->shown >= strips)
            return 0;
    }
}
