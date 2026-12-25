#include "../types/surface.h"

/* the original's stack frame, as far as this uses it */
typedef struct RotateFrame {
    uint8_t unused_00[0x0c];
    int32_t height;         /* 0x0c */
    uint32_t unused_10;
    int32_t width;          /* 0x14 */
    uint8_t unused_18[0x10];
    int32_t rect[4];        /* 0x28 */
    uint8_t unused_38[0x14];
    int32_t dy;             /* 0x4c */
} RotateFrame;
_Static_assert(offsetof(RotateFrame, rect) == 0x28 && offsetof(RotateFrame, dy) == 0x4c, "RotateFrame");

/* the sine/cosine table Wipe_EnsureTables fills in, 512 fixed-point entries */
#define ROT_TABLE ((int32_t *)ADDR(Math_Cosines))

/* arithmetic shift right by 16 */
static int32_t Sar16(int32_t value)
{
    uint32_t bits = (uint32_t)value;
    return (int32_t)((bits >> 16) | (value < 0 ? 0xffff0000u : 0u));
}

/* Draws the picture as 8x8 tiles turned around its middle, less and less as progress grows. */
GAME_FN(0x55ab20, CDECLCALL, uint32_t, Wipe_RotateTiles,
        (uint32_t dst, uint32_t src, int32_t x, int32_t y,
         int32_t progress, uint32_t mode, uint32_t extra, uint32_t last))
{
    if (progress <= 0) {
        return 0;
    }

    /* past a quarter turn the whole surface is drawn in one call, no tiling */
    if (progress >= 0x100) {
        if (mode <= 3) {
            if (mode == 0) {
                return VCALL(dst, SURFACE_DRAW, src, x, y, 0, 0, last);
            }
            if (mode == 1) {
                return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, 0, 0, last);
            }
            if (mode == 2) {
                return VCALL(dst, 0x20, src, x, y, extra, 0, 0, last);
            }
            return VCALL(dst, 0x4c, src, x, y, 0, 0, last);
        }
    }

    RotateFrame *frame = (RotateFrame *)guest_frame();
    VCALL(src, SURFACE_GET_SIZE, &frame->width, &frame->height);
    CALL(Wipe_EnsureTables);

    int32_t height = frame->height;
    uint32_t angle = (0x100u - (uint32_t)progress) * 2u;
    if (height <= 0) {
        return 0;
    }

    int32_t width = frame->width;
    if (width <= 0) {
        return 0;
    }

    for (int32_t outer = 0; outer < height; outer += 8) {
        uint32_t index_a = (angle - 0x80u) & 0x1ffu;
        uint32_t index_b = angle & 0x1ffu;

        for (int32_t inner = 0; inner < width; inner += 8) {
            int32_t u_off = inner - width / 2;
            int32_t v_off = outer - height / 2;

            int32_t rot_a = ROT_TABLE[index_a];
            int32_t rot_b = ROT_TABLE[index_b];
            frame->dy = v_off;

            int32_t delta_y = Sar16(rot_b * v_off) + Sar16(rot_a * u_off);
            int32_t delta_x = Sar16(rot_b * u_off) - Sar16(rot_a * v_off);

            int32_t u = inner;
            int32_t v = outer;
            int32_t tile_width = 8;
            int32_t tile_height = 8;

            if (u < 0) u = 0;
            if (v < 0) v = 0;

            if (u + 8 > width) {
                tile_width = width - u;
            }
            if (v + 8 > height) {
                tile_height = height - v;
            }

            WIN32(SetRect, frame->rect, u, v, u + tile_width, v + tile_height);

            if (mode <= 3) {
                int32_t saved_v_off = frame->dy;
                int32_t draw_x = x + u - u_off + delta_x;
                int32_t draw_y = y + v - saved_v_off + delta_y;
                if (mode == 0) {
                    VCALL(dst, SURFACE_DRAW, src, draw_x, draw_y, frame->rect, 0, last);
                } else if (mode == 1) {
                    VCALL(dst, SURFACE_COPY_KEYED, src, draw_x, draw_y, frame->rect, 0, last);
                } else if (mode == 2) {
                    VCALL(dst, 0x20, src, draw_x, draw_y, extra, frame->rect, 0, last);
                } else {
                    VCALL(dst, 0x4c, src, draw_x, draw_y, frame->rect, 0, last);
                }
            }
        }
    }

    return 0;
}
