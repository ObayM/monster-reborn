#include "../pictures.h"
#include "../types/surface.h"

/* Draws src over dst faded in by progress (0 to 0x100), in one of four ways */
GAME_FN(0x557760, CDECLCALL, uint32_t, Wipe_Fade,
        (uint32_t dst, uint32_t src, uint32_t x, uint32_t y, int32_t progress, uint32_t mode, uint32_t extra,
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

    uint32_t picture = src;
    int32_t level = progress;

    /* the size is written over two of the argument slots */
    uint8_t *frame = (uint8_t *)guest_frame();
    VCALL(src, SURFACE_GET_SIZE, (uint32_t)(frame + 0x20), (uint32_t)(frame + 0x14));

    if (mode > 3)
        return 0xffffffff;

    uint32_t to = ORIG_STACK(uint32_t, 0x10);
    uint32_t to_x = ORIG_STACK(uint32_t, 0x18);
    uint32_t to_y = ORIG_STACK(uint32_t, 0x1c);
    uint32_t flags = ORIG_STACK(uint32_t, 0x2c);
    switch (mode) {
    case 0:
        return VCALL(to, 0x18, picture, to_x, to_y, level, 0, 0, flags);
    case 1:
        return VCALL(to, 0x10, picture, to_x, to_y, level, 0, 0, flags);
    case 2:
        return VCALL(to, 0x20, picture, to_x, to_y, level, 0, 0, flags);
    default:
        return VCALL(to, SURFACE_DRAW_FADED, picture, to_x, to_y, level, 0, 0, flags);
    }
}
