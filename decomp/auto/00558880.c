#include "../types/surface.h"

/* Strips of rows open one after another. */
GAME_FN(0x558880, CDECLCALL, uint32_t, Wipe_RowStripsRun,
        (uint32_t image, uint32_t target, uint32_t x, uint32_t y, uint32_t amount,
         uint32_t from_top, uint32_t mode, uint32_t extra, uint32_t strip, uint32_t color)) {
    int32_t count = (int32_t)amount;

    if (count <= 0) {
        return 0;
    }

    if (count >= 0x100 && mode <= 3u) {
        uint32_t vtbl = *(volatile uint32_t *)target;

        switch (mode) {
        case 0:
            return CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), target, image, x, y, 0, 0, color);
        case 1:
            return CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_COPY_KEYED), target, image, x, y, 0, 0, color);
        case 2:
            return CALL_THIS(FIELD(uint32_t, vtbl, 0x20), target, image, x, y, extra, 0, 0, color);
        default:
            return CALL_THIS(FIELD(uint32_t, vtbl, 0x4c), target, image, x, y, 0, 0, color);
        }
    }

    /* the image parameter is reused for the height and amount for how far down the strips are */
    uint32_t obj = image;
    uint32_t width;
    VCALL(obj, SURFACE_GET_SIZE, &width, &image);

    int32_t strips = (int32_t)(image + strip + 1u) / (int32_t)strip;
    int32_t total = (int32_t)(((uint32_t)strips + strip) * (uint32_t)count) / 256;
    uint32_t clip[4];
    clip[0] = 0;
    clip[2] = width;
    if (strips <= 0) {
        return 0;
    }

    amount = 0;
    int32_t i = 0, left = total;
    do {
        if (i >= total) {
            break;
        }
        uint32_t chunk = left > (int32_t)strip ? strip : (uint32_t)left;
        uint32_t top, bottom;
        if ((uint8_t)from_top != 0) {
            top = amount;
            bottom = amount + chunk;
        } else {
            bottom = image - amount;
            top = bottom - chunk;
        }
        if ((int32_t)bottom > (int32_t)image) {
            bottom = image - 1u;
        }
        if ((int32_t)top < 0) {
            top = 0;
        }
        clip[1] = top;
        clip[3] = bottom;

        uint32_t row_y = top + y;
        switch (mode) {
        case 0:
            VCALL(target, SURFACE_DRAW, obj, x, row_y, clip, 0, color);
            break;
        case 1:
            VCALL(target, SURFACE_COPY_KEYED, obj, x, row_y, clip, 0, color);
            break;
        case 2:
            VCALL(target, 0x20, obj, x, row_y, extra, clip, 0, color);
            break;
        case 3:
            VCALL(target, 0x4c, obj, x, row_y, clip, 0, color);
            break;
        }

        i++;
        left--;
        amount += strip;
    } while (i < strips);

    return 0;
}
