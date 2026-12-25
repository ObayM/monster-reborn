#include "../pictures.h"
#include "../types/surface.h"

/* Draws a square of src that grows from the middle with progress (0 to 0x100) */
GAME_FN(0x54fbf0, CDECLCALL, uint32_t, Wipe_GrowFromCenter,
        (uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t progress, uint32_t mode, uint32_t extra,
         uint32_t last)) {
    uint32_t picture = src;
    int32_t level = progress;

    if (level <= 0)
        return 0;

    if (level >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, picture, x, y, 0, 0, last);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, picture, x, y, 0, 0, last);
        case 2:
            return VCALL(dst, 0x20, picture, x, y, extra, 0, 0, last);
        case 3:
            return VCALL(dst, 0x4c, picture, x, y, 0, 0, last);
        }
    }

    /* the size goes into the progress and src slots, which keep their values if it writes nothing */
    VCALL(picture, SURFACE_GET_SIZE, &progress, &src);

    int32_t width = progress;
    int32_t height = src;
    int32_t reach = ((height > width ? height : width) * level) >> 8;

    int32_t half = reach >> 1;
    int32_t left = (width >> 1) - half;
    int32_t top = (height >> 1) - half;
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;

    int32_t part_width = left + reach > width ? width - left : reach;
    int32_t part_height = reach + top > height ? height - top : reach;

    int32_t rect[4];
    WIN32(SetRect, rect, left, top, left + part_width, top + part_height);

    if (mode > 3)
        return 0;

    switch (mode) {
    case 0:
        VCALL(dst, SURFACE_DRAW, picture, left + x, top + y, rect, 0, last);
        break;
    case 1:
        VCALL(dst, SURFACE_COPY_KEYED, picture, left + x, top + y, rect, 0, last);
        break;
    case 2:
        VCALL(dst, 0x20, picture, left + x, top + y, extra, rect, 0, last);
        break;
    case 3:
        VCALL(dst, 0x4c, picture, left + x, top + y, rect, 0, last);
        break;
    }
    return 0;
}
