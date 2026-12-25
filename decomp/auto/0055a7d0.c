#include "../types/surface.h"

/* 16.16 fixed point product down to an integer (one is 0x10000 in the cosine table) */
static int32_t FixedMul(int32_t factor, int32_t value) {
    uint32_t product = (uint32_t)factor * (uint32_t)value;
    uint32_t whole = product >> 16;
    if (product & 0x80000000u)
        whole |= 0xffff0000u;
    return whole;
}

/* Draws the picture as 4x4 squares turned around its middle, less and less as progress grows. */
GAME_FN(0x55a7d0, CDECLCALL, uint32_t, Wipe_RotateSquares,
        (uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t progress, uint32_t mode, uint32_t extra,
         uint32_t last)) {
    int32_t width = 0;
    int32_t height = 0;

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
        case 3:
            return VCALL(dst, 0x4c, src, x, y, 0, 0, last);
        }
    }

    VCALL(src, SURFACE_GET_SIZE, &width, &height);
    CALL(Wipe_EnsureTables);
    /* the turn left to draw, in 0x200ths of a full one */
    uint32_t angle = (0x100 - progress) * 2;
    if (height <= 0)
        return 0;

    for (int32_t tile_y = 0; tile_y < height; tile_y += 4) {
        if (width <= 0)
            continue;
        uint32_t sine_at = (angle - 0x80) & 0x1ff;
        uint32_t cosine_at = angle & 0x1ff;
        for (int32_t tile_x = 0; tile_x < width; tile_x += 4) {
            int32_t dx = tile_x - width / 2;
            int32_t dy = tile_y - height / 2;
            int32_t sine = Math_Cosines[sine_at];
            int32_t cosine = Math_Cosines[cosine_at];
            int32_t turned_y = FixedMul(cosine, dy) + FixedMul(sine, dx);
            int32_t turned_x = FixedMul(cosine, dx) - FixedMul(sine, dy);

            int32_t left = tile_x < 0 ? 0 : tile_x;
            int32_t top = tile_y < 0 ? 0 : tile_y;
            int32_t tile_width = 4;
            if (left + 4 > width)
                tile_width = width - left;
            int32_t tile_height = 4;
            if (top + 4 > height)
                tile_height = height - top;

            int32_t rect[4];
            WIN32(SetRect, rect, left, top, left + tile_width, top + tile_height);
            switch (mode) {
            case 0:
                VCALL(dst, SURFACE_DRAW, src, left - dx + turned_x + x, top - dy + turned_y + y, rect, 0, last);
                break;
            case 1:
                VCALL(dst, SURFACE_COPY_KEYED, src, left - dx + turned_x + x, top - dy + turned_y + y, rect, 0, last);
                break;
            case 2:
                VCALL(dst, 0x20, src, left - dx + turned_x + x, top - dy + turned_y + y, extra, rect, 0, last);
                break;
            case 3:
                VCALL(dst, 0x4c, src, left - dx + turned_x + x, top - dy + turned_y + y, rect, 0, last);
                break;
            }
        }
    }
    return 0;
}
