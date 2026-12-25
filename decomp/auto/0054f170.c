#include "../pictures.h"
#include "../types/surface.h"

/* Draws random 4x2 specks of src over dst, more of them towards the top and the later */
GAME_FN(0x54f170, CDECLCALL, uint32_t, Wipe_SpecksFromTop,
        (uint32_t dst, uint32_t src, int32_t offset_x, int32_t offset_y, int32_t progress, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (progress <= 0)
        return 0;

    if (progress >= 0x100 && mode <= 3) {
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

    uint32_t picture = src;
    int32_t measured;
    /* the height comes back in src's slot */
    VCALL(picture, SURFACE_GET_SIZE, &measured, &src);

    int32_t width = measured;
    int32_t height = src;

    for (int32_t y = 0; y < height; y += 2) {
        for (int32_t x = 0; x < width; x += 4) {
            int32_t roll = CALL(Rand_Next) & 0xff;
            /* the further down a speck sits, the likelier it is skipped */
            if (roll > ((height - y - 1) << 8) / height + progress * 2 - 0x100)
                continue;

            int32_t speck_width = 4;
            int32_t speck_height = 2;
            if (x + 4 > width)
                speck_width = width - x;
            if (y + 2 > height)
                speck_height = height - y;

            int32_t rect[4];
            WIN32(SetRect, rect, x, y, x + speck_width, y + speck_height);

            int32_t to_x = x + offset_x;
            int32_t to_y = y + offset_y;
            switch (mode) {
            case 0:
                VCALL(dst, SURFACE_DRAW, picture, to_x, to_y, rect, 0, last);
                break;
            case 1:
                VCALL(dst, SURFACE_COPY_KEYED, picture, to_x, to_y, rect, 0, last);
                break;
            case 2:
                VCALL(dst, 0x20, picture, to_x, to_y, extra, rect, 0, last);
                break;
            case 3:
                VCALL(dst, 0x4c, picture, to_x, to_y, rect, 0, last);
                break;
            }
        }
    }

    return 0;
}
