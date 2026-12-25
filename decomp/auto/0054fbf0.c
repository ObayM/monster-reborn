#include "../decomp.h"

static int32_t sar32(int32_t value, unsigned shift) {
    if (value >= 0) return (int32_t)((uint32_t)value >> shift);
    return (int32_t)~((~(uint32_t)value) >> shift);
}

/* clipped blit/copy with a fast path for large counts */
GAME_FN(0x54fbf0, CDECLCALL, uint32_t, Wipe_GrowFromCenter,
        (uint32_t dst, uint32_t src, uint32_t pos_x, uint32_t pos_y,
         uint32_t progress, uint32_t mode, uint32_t extra, uint32_t flags)) {
    uint32_t draw = dst;
    uint32_t source = src;
    int32_t count = (int32_t)progress;

    if (count <= 0) return 0;

    if (count >= 0x100 && mode <= 3u) {
        uint32_t vtbl = *(uint32_t *)draw;
        switch (mode) {
        case 0:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x0c), draw, source, pos_x, pos_y, 0, 0, flags);
        case 1:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x08), draw, source, pos_x, pos_y, 0, 0, flags);
        case 2:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x20), draw, source, pos_x, pos_y, extra, 0, 0, flags);
        case 3:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x4c), draw, source, pos_x, pos_y, 0, 0, flags);
        }
    }

    /* the size goes into the progress and src slots, which keep their values if it writes nothing */
    uint32_t src_vtbl = *(uint32_t *)source;
    CALL_THIS(*(uint32_t *)(src_vtbl + 0x38), source, &progress, &src);

    int32_t width = (int32_t)progress;
    int32_t height = (int32_t)src;
    int32_t reach = sar32((int32_t)((uint32_t)(height > width ? height : width) * (uint32_t)count), 8);

    int32_t half = sar32(reach, 1);
    int32_t x = (int32_t)((uint32_t)sar32(width, 1) - (uint32_t)half);
    int32_t y = (int32_t)((uint32_t)sar32(height, 1) - (uint32_t)half);

    if (x < 0) x = 0;
    if (y < 0) y = 0;

    int32_t w = (int32_t)((uint32_t)x + (uint32_t)reach) > width ? (int32_t)((uint32_t)width - (uint32_t)x) : reach;
    int32_t h = (int32_t)((uint32_t)reach + (uint32_t)y) > height ? (int32_t)((uint32_t)height - (uint32_t)y) : reach;

    uint32_t clip[4];
    WIN32(SetRect, clip, (uint32_t)x, (uint32_t)y,
             (uint32_t)x + (uint32_t)w, (uint32_t)y + (uint32_t)h);

    if (mode > 3u) return 0;

    uint32_t draw_vtbl = *(uint32_t *)draw;
    uint32_t left = (uint32_t)x + pos_x;
    uint32_t top = (uint32_t)y + pos_y;
    uint32_t rect = (uint32_t)(uintptr_t)clip;

    switch (mode) {
    case 0:
        CALL_THIS(*(uint32_t *)(draw_vtbl + 0x0c), draw, source, left, top, rect, 0, flags);
        return 0;
    case 1:
        CALL_THIS(*(uint32_t *)(draw_vtbl + 0x08), draw, source, left, top, rect, 0, flags);
        return 0;
    case 2:
        CALL_THIS(*(uint32_t *)(draw_vtbl + 0x20), draw, source, left, top, extra, rect, 0, flags);
        return 0;
    case 3:
        CALL_THIS(*(uint32_t *)(draw_vtbl + 0x4c), draw, source, left, top, rect, 0, flags);
        return 0;
    }
    return 0;
}
