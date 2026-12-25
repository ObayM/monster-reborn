#include "../pictures.h"
#include "../types/std.h"

/* scaled blit dispatch: direct through object vtable when scaling up, else clip a scaled RECT */
GAME_FN(0x54fe40, CDECLCALL, uint32_t, Wipe_GrowFromCorner,
        (uint32_t dst, uint32_t src, uint32_t x, uint32_t y,
         uint32_t scale, uint32_t corner, uint32_t extra, uint32_t flags)) {
    if ((int32_t)scale <= 0) {
        return 0;
    }

    if ((int32_t)scale >= 0x100 && corner <= 3u) {
        switch (corner) {
        case 0:
            return VCALL((void *)dst, 0x0c, src, x, y, 0u, 0u, flags);
        case 1:
            return VCALL((void *)dst, 0x08, src, x, y, 0u, 0u, flags);
        case 2:
            return VCALL((void *)dst, 0x20, src, x, y, extra, 0u, 0u, flags);
        case 3:
            return VCALL((void *)dst, 0x4c, src, x, y, 0u, 0u, flags);
        }
    }

    /* ask the source picture for its size; it stores width and height into scale and src */
    uint32_t picture = src;
    uint32_t zoom = scale;
    VCALL((void *)picture, 0x38, &scale, &src);

    int32_t width = (int32_t)scale;
    int32_t height = (int32_t)src;
    int32_t longest = (height > width) ? height : width;
    int32_t grow = (int32_t)((uint32_t)longest * zoom) >> 8;

    int32_t right = grow > width ? width : grow;
    int32_t bottom = grow > height ? height : grow;

    uint32_t rect[4];
    WIN32(SetRect, rect, 0u, 0u, (uint32_t)right, (uint32_t)bottom);

    if (corner > 3u) {
        return 0;
    }

    switch (corner) {
    case 0:
        VCALL((void *)dst, 0x0c, picture, x, y, rect, 0u, flags);
        return 0;
    case 1:
        VCALL((void *)dst, 0x08, picture, x, y, rect, 0u, flags);
        return 0;
    case 2:
        VCALL((void *)dst, 0x20, picture, x, y, extra, rect, 0u, flags);
        return 0;
    case 3:
        VCALL((void *)dst, 0x4c, picture, x, y, rect, 0u, flags);
        return 0;
    }
    return 0;
}
