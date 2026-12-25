#include "../decomp.h"

/* dispatches a blit through a vtable, slicing vertically when required */
GAME_FN(0x54e030, CDECLCALL, uint32_t, Wipe_FlipRows,
        (uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
         int32_t a4, uint32_t a5, uint32_t a6, uint32_t a7))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    /* the arguments are read back off the frame: the measuring call below writes
     * the real width and height into the a4 and a1 slots, and a7 becomes the row counter */
    int32_t width = *(int32_t *)(frame + 0x24);
    if (width <= 0)
        return 0;

    uint32_t mode = *(uint32_t *)(frame + 0x28);
    if (width >= 0x100 && mode <= 3u) {
        uint32_t draw = *(uint32_t *)(frame + 0x14);
        uint32_t image = *(uint32_t *)(frame + 0x18);
        uint32_t sx = *(uint32_t *)(frame + 0x1c);
        uint32_t sy = *(uint32_t *)(frame + 0x20);
        uint32_t extra = *(uint32_t *)(frame + 0x2c);
        uint32_t counter = *(uint32_t *)(frame + 0x30);
        uint32_t vtbl = *(uint32_t *)draw;

        switch (mode) {
        case 0:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x0c), draw, image, sx, sy, 0u, 0u, counter);
        case 1:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x08), draw, image, sx, sy, 0u, 0u, counter);
        case 2:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x20), draw, image, sx, sy, extra, 0u, 0u, counter);
        default:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x4c), draw, image, sx, sy, 0u, 0u, counter);
        }
    }

    /* narrow image: ask the object how tall it is, then blit it one row at a time */
    uint32_t image = *(uint32_t *)(frame + 0x18);
    uint32_t vtbl = *(uint32_t *)image;
    CALL_THIS(*(uint32_t *)(vtbl + 0x38), image, frame + 0x24, frame + 0x18);

    int32_t height = *(int32_t *)(frame + 0x18);
    if (height <= 0)
        return 0;

    uint32_t draw = *(uint32_t *)(frame + 0x14);
    uint32_t counter = *(uint32_t *)(frame + 0x30);
    uint32_t *rect = (uint32_t *)frame;
    int32_t y = 0;

    do {
        int32_t next = y + 1;
        *(uint32_t *)(frame + 0x30) = next;

        int32_t rowWidth = *(int32_t *)(frame + 0x24);
        WIN32(SetRect, rect, 0, y, rowWidth, next);

        uint32_t mode = *(uint32_t *)(frame + 0x28);
        uint32_t sx = *(uint32_t *)(frame + 0x1c);
        uint32_t sy = *(uint32_t *)(frame + 0x20);
        uint32_t extra = *(uint32_t *)(frame + 0x2c);
        uint32_t srcY = (uint32_t)*(int32_t *)(frame + 0x18) - (uint32_t)y + sy - 1u;
        uint32_t vtbl = *(uint32_t *)draw;

        switch (mode) {
        case 0:
            CALL_THIS(*(uint32_t *)(vtbl + 0x0c), draw, image, sx, srcY, rect, 0u, counter);
            break;
        case 1:
            CALL_THIS(*(uint32_t *)(vtbl + 0x08), draw, image, sx, srcY, rect, 0u, counter);
            break;
        case 2:
            CALL_THIS(*(uint32_t *)(vtbl + 0x20), draw, image, sx, srcY, extra, rect, 0u, counter);
            break;
        case 3:
            CALL_THIS(*(uint32_t *)(vtbl + 0x4c), draw, image, sx, srcY, rect, 0u, counter);
            break;
        default:
            break;
        }

        y = *(int32_t *)(frame + 0x30);
        height = *(int32_t *)(frame + 0x18);
    } while (y < height);

    return 0;
}
