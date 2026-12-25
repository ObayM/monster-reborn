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

/* Draws the picture as tiles, one every 4 pixels, that grow with progress */
GAME_FN(0x554320, CDECLCALL, uint32_t, Wipe_GrowTiles,
        (uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t progress, uint32_t mode, uint32_t extra,
         uint32_t last)) {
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

    int32_t width = src;
    int32_t height;
    VCALL(src, SURFACE_GET_SIZE, &width, &height);
    int32_t size = progress >> 6;

    for (int32_t tile_y = 0; tile_y < height; tile_y += 4) {
        for (int32_t tile_x = 0; tile_x < width; tile_x += 4) {
            int32_t left = tile_x < 0 ? 0 : tile_x;
            int32_t top = tile_y < 0 ? 0 : tile_y;
            int32_t tile_width = left + size > width ? width - left : size;
            int32_t tile_height = top + size > height ? height - top : size;
            int32_t rect[4];
            WIN32(SetRect, rect, left, top, left + tile_width, top + tile_height);
            DrawPart(mode, dst, src, left + x, top + y, rect, extra, last);
        }
    }
    return 0;
}
