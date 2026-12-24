#include "../decomp.h"

/* tile-drawing dispatch helper */
GAME_FN(0x554320, CDECLCALL, uint32_t, sub_554320,
        (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8))
{
    int32_t size = (int32_t)a5;

    if (size <= 0) {
        return 0;
    }

    if (size >= 0x100 && a6 <= 3u) {
        uint32_t vtbl = *(uint32_t *)a1;

        switch (a6) {
        case 0:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x0c), a1,
                             a2, a3, a4, 0u, 0u, a8);
        case 1:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x08), a1,
                             a2, a3, a4, 0u, 0u, a8);
        case 2:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x20), a1,
                             a2, a3, a4, a7, 0u, 0u, a8);
        case 3:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x4c), a1,
                             a2, a3, a4, 0u, 0u, a8);
        default:
            break;
        }
    }

    uint32_t source = a2;
    /* the original reuses the source argument's slot for the width */
    int32_t width = (int32_t)a2, height;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, source, 0), 0x38), source, &width, &height);

    int32_t step = size >> 6;
    int32_t y = 0;

    if (height <= 0) {
        return 0;
    }

    do {
        if (width > 0) {
            int32_t x = 0;
            do {
                int32_t x0 = x < 0 ? 0 : x;
                int32_t y0 = y < 0 ? 0 : y;

                int32_t clip_w = step;
                if (x0 + step > width) {
                    clip_w = width - x0;
                }

                int32_t clip_h = step;
                if (y0 + step > height) {
                    clip_h = height - y0;
                }

                uint32_t rect[4];
                CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, x0, y0, x0 + clip_w, y0 + clip_h);

                uint32_t call_x = (uint32_t)x0 + a3;
                uint32_t call_y = (uint32_t)y0 + a4;

                switch (a6) {
                case 0:
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a1, 0), 0x0c), a1,
                              source, call_x, call_y, rect, 0u, a8);
                    break;
                case 1:
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a1, 0), 0x08), a1,
                              source, call_x, call_y, rect, 0u, a8);
                    break;
                case 2:
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a1, 0), 0x20), a1,
                              source, call_x, call_y, a7, rect, 0u, a8);
                    break;
                case 3:
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, a1, 0), 0x4c), a1,
                              source, call_x, call_y, rect, 0u, a8);
                    break;
                default:
                    break;
                }

                x += 4;
            } while (x < width);
        }
        y += 4;
    } while (y < height);

    return 0;
}
