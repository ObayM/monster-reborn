/* Wipes: blinds, squares, circles, dithers */
#include "../types/surface.h"

/* one of four ways of drawing src onto dst, all or the part in rect */
static void DrawPart(uint32_t mode, uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t *rect,
                     uint32_t extra, uint32_t last) {
    if (mode == 0)
        VCALL(dst, SURFACE_DRAW, src, x, y, rect, 0, last);
    else if (mode == 1)
        VCALL(dst, SURFACE_COPY_KEYED, src, x, y, rect, 0, last);
    else if (mode == 2)
        VCALL(dst, 0x20, src, x, y, extra, rect, 0, last);
    else
        VCALL(dst, 0x4c, src, x, y, rect, 0, last);
}

/* Uncovers downward with six shifted lines at the edge. */
GAME_FN(0x551b60, CDECLCALL, uint32_t, Wipe_TornEdge,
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
        default:
            return VCALL(dst, 0x4c, src, x, y, 0, 0, last);
        }
    }

    int32_t width_slot = src;
    int32_t height_slot = progress;
    VCALL(src, SURFACE_GET_SIZE, &width_slot, &height_slot);
    int32_t width = width_slot;
    int32_t height = height_slot;
    int32_t edge = progress * height >> 8;
    int32_t rect[4];

    /* only the first part is clamped to the height, the lines below it aren't */
    WIN32(SetRect, rect, 0, 0, width, edge <= height ? edge : height);
    if (mode <= 3)
        DrawPart(mode, dst, src, x, y, rect, extra, last);
    WIN32(SetRect, rect, 0, edge, width, edge + 1);
    if (mode <= 3) {
        int32_t shift = width / 9;
        int32_t row = edge + y;
        DrawPart(mode, dst, src, x - shift, row, rect, extra, last);
    }
    WIN32(SetRect, rect, 0, edge + 1, width, edge + 2);
    if (mode <= 3) {
        int32_t shift = width / 9;
        int32_t row = edge + y;
        DrawPart(mode, dst, src, x + shift, row + 1, rect, extra, last);
    }
    WIN32(SetRect, rect, 0, edge + 2, width, edge + 3);
    if (mode <= 3) {
        int32_t shift = width * 2 / 9;
        int32_t row = edge + y;
        DrawPart(mode, dst, src, x - shift, row + 2, rect, extra, last);
    }
    WIN32(SetRect, rect, 0, edge + 3, width, edge + 4);
    if (mode <= 3) {
        int32_t shift = width * 2 / 9;
        int32_t row = edge + y;
        DrawPart(mode, dst, src, x + shift, row + 3, rect, extra, last);
    }
    WIN32(SetRect, rect, 0, edge + 4, width, edge + 5);
    if (mode <= 3) {
        int32_t shift = width / 3;
        int32_t row = edge + y;
        DrawPart(mode, dst, src, x - shift, row + 4, rect, extra, last);
    }
    WIN32(SetRect, rect, 0, edge + 5, width, edge + 6);
    if (mode <= 3) {
        int32_t shift = width / 3;
        int32_t row = edge + y;
        DrawPart(mode, dst, src, x + shift, row + 5, rect, extra, last);
    }
    return 0;
}

/* one of four ways of drawing src onto dst, all or the part in rect */
static void GrowTiles_DrawPart(uint32_t mode, uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t *rect,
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
            GrowTiles_DrawPart(mode, dst, src, left + x, top + y, rect, extra, last);
        }
    }
    return 0;
}
