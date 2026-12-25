#include "../types/surface.h"

/* the original's stack frame, as far as this uses it */
typedef struct RotateFrame {
    uint32_t unused_00;
    int32_t height;         /* 0x04 */
    int32_t x;              /* 0x08 */
    int32_t y;              /* 0x0c */
    uint32_t scratch;       /* 0x10 */
    int32_t width;          /* 0x14 */
    int32_t *cos_x;         /* 0x18  into Math_Cosines */
    int32_t *cos_y;         /* 0x1c */
    uint32_t phase;         /* 0x20 */
    int32_t rect[4];        /* 0x24 */
    uint8_t unused_34[0x14];
    uint32_t turn;          /* 0x48 */
} RotateFrame;
_Static_assert(offsetof(RotateFrame, rect) == 0x24 && offsetof(RotateFrame, turn) == 0x48, "RotateFrame");

/* Draws the picture as 4x2 blocks moved out of place, less and less as progress grows. */
GAME_FN(0x55a0c0, CDECLCALL, uint32_t, Wipe_RotateBlocks,
        (uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t progress, uint32_t mode, uint32_t extra,
         uint32_t last)) {
    RotateFrame *frame = (RotateFrame *)guest_frame();

    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, src, x, y, 0, 0, last);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, 0, 0, last);
        case 2:
            return VCALL(dst, 0x20, src, x, y, extra, 0, 0, last);
        default:
            return VCALL(dst, 0x4c, src, x, y, 0, 0, last);
        }
    }

    VCALL(src, SURFACE_GET_SIZE, &frame->width, &frame->height);
    CALL(Wipe_EnsureTables);
    int32_t width = frame->width;
    int32_t height = frame->height;
    frame->y = 0;
    uint32_t sum = (uint32_t)width + height;
    frame->turn = sum - ((int32_t)(sum * progress) >> 8);
    frame->phase = (0x100 - progress) * 2;
    if (height <= 0)
        return 0;

    for (int32_t row = 0; row < height; row += 2, frame->y = row) {
        frame->x = 0;
        if (width > 0) {
            uint32_t phase = frame->phase;
            frame->cos_x = &Math_Cosines[phase >> 2 & 0x1ff];
            frame->cos_y = &Math_Cosines[(phase - 0x80) & 0x1ff];

            for (int32_t col = 0; col < width; col += 4, frame->x = col) {
                int32_t cos_x = *frame->cos_x;
                int32_t cos_y = *frame->cos_y;
                uint32_t moved_x = (uint32_t)(col - width / 2) * cos_x;
                uint32_t moved_y = (uint32_t)(row - height / 2) * cos_y;
                int32_t left = col < 0 ? 0 : col;
                int32_t top = row < 0 ? 0 : row;
                int32_t block_width = 4;
                if (left + 4 > width)
                    block_width = width - left;
                frame->scratch = block_width;
                int32_t block_height = 2;
                if (top + 2 > height)
                    block_height = height - top;
                WIN32(SetRect, frame->rect, left, top, left + block_width, top + block_height);

                if (mode <= 3) {
                    uint32_t vtbl = FIELD(uint32_t, dst, 0);
                    frame->scratch = vtbl;
                    uint32_t turn = frame->turn;
                    uint32_t draw_y = WIN32(MulDiv, turn, moved_y, 0x1000000) + top + y;
                    uint32_t draw_x = WIN32(MulDiv, turn, moved_x, 0x1000000) + left + x;

                    switch (mode) {
                    case 0:
                        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), dst, src, draw_x, draw_y, frame->rect, 0,
                                  last);
                        break;
                    case 1:
                        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_COPY_KEYED), dst, src, draw_x, draw_y, frame->rect, 0,
                                  last);
                        break;
                    case 2:
                        CALL_THIS(FIELD(uint32_t, vtbl, 0x20), dst, src, draw_x, draw_y, extra, frame->rect, 0, last);
                        break;
                    default:
                        CALL_THIS(FIELD(uint32_t, vtbl, 0x4c), dst, src, draw_x, draw_y, frame->rect, 0, last);
                        break;
                    }
                }
            }
        }
    }
    return 0;
}
