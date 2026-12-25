#include "../types/surface.h"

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

/* Draws the picture in 8x8 cells, the ones whose place in Wipe_DitherOrder the level has reached */
GAME_FN(0x556720, CDECLCALL, uint32_t, Wipe_Dither8,
        (uint32_t dst, uint32_t src, int32_t offset_x, int32_t offset_y, int32_t level, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (level <= 0)
        return 0;
    if (level >= 0x100 && mode <= 3) {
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

    /* from here the width is kept in src's own slot */
    uint32_t source = src;
    int32_t height;
    int32_t rect[4];
    VCALL(source, SURFACE_GET_SIZE, &src, &height);

    for (int32_t y = 0; y < height; y += 8) {
        for (int32_t x = 0; x < (int32_t)src; x += 8) {
            int32_t width = src;
            if (Wipe_DitherOrder[((x >> 3 & 3) + (y >> 1 & ~3)) & 0x0f] <= level >> 4) {
                int32_t left = x < 0 ? 0 : x;
                int32_t top = y < 0 ? 0 : y;
                int32_t right = left + 8 <= width ? left + 8 : width;
                int32_t bottom = top + 8 <= height ? top + 8 : height;
                WIN32(SetRect, rect, left, top, right, bottom);
                DrawPart(mode, dst, source, left + offset_x, top + offset_y, rect, extra, last);
            }
        }
    }
    return 0;
}
