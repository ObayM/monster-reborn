#include "../decomp.h"

/* draws a surface as a growing grid of tiles, or in one call when it already covers the screen */
GAME_FN(0x554320, CDECLCALL, uint32_t, Wipe_GrowTiles,
        (uint32_t dest, uint32_t source, uint32_t x, uint32_t y,
         uint32_t size, uint32_t mode, uint32_t extra, uint32_t param))
{
    int32_t grow = (int32_t)size;

    if (grow <= 0) {
        return 0;
    }

    if (grow >= 0x100 && mode <= 3u) {
        uint32_t vtbl = *(uint32_t *)dest;

        switch (mode) {
        case 0:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x0c), dest, source, x, y, 0u, 0u, param);
        case 1:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x08), dest, source, x, y, 0u, 0u, param);
        case 2:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x20), dest, source, x, y, extra, 0u, 0u, param);
        case 3:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x4c), dest, source, x, y, 0u, 0u, param);
        default:
            break;
        }
    }

    uint32_t surface = source;
    /* the original reuses the source argument's slot for the width */
    int32_t width = (int32_t)source, height;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, surface, 0), 0x38), surface, &width, &height);

    int32_t step = grow >> 6;
    int32_t tile_y = 0;

    if (height <= 0) {
        return 0;
    }

    do {
        if (width > 0) {
            int32_t tile_x = 0;
            do {
                int32_t x0 = tile_x < 0 ? 0 : tile_x;
                int32_t y0 = tile_y < 0 ? 0 : tile_y;

                int32_t clip_w = step;
                if (x0 + step > width) {
                    clip_w = width - x0;
                }

                int32_t clip_h = step;
                if (y0 + step > height) {
                    clip_h = height - y0;
                }

                uint32_t rect[4];
                WIN32(SetRect, rect, x0, y0, x0 + clip_w, y0 + clip_h);

                uint32_t draw_x = (uint32_t)x0 + x;
                uint32_t draw_y = (uint32_t)y0 + y;

                switch (mode) {
                case 0:
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dest, 0), 0x0c), dest,
                              surface, draw_x, draw_y, rect, 0u, param);
                    break;
                case 1:
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dest, 0), 0x08), dest,
                              surface, draw_x, draw_y, rect, 0u, param);
                    break;
                case 2:
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dest, 0), 0x20), dest,
                              surface, draw_x, draw_y, extra, rect, 0u, param);
                    break;
                case 3:
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dest, 0), 0x4c), dest,
                              surface, draw_x, draw_y, rect, 0u, param);
                    break;
                default:
                    break;
                }

                tile_x += 4;
            } while (tile_x < width);
        }
        tile_y += 4;
    } while (tile_y < height);

    return 0;
}
