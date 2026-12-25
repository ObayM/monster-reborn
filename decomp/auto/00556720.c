#include "../decomp.h"

/* blits clipped 8x8 pattern cells through an object's virtual draw methods */
GAME_FN(0x556720, CDECLCALL, uint32_t, Wipe_Dither8,
        (uint32_t dst, uint32_t src, uint32_t offx, uint32_t offy, int32_t level,
         uint32_t mode, uint32_t extra, uint32_t last))
{
    uint32_t surface = src;   /* the size call below reports the width through src's own slot */
    uint32_t vtbl, fn, dither_index, row_base;
    int32_t height, width, threshold, dither;
    int32_t x, y, left, top, left8, top8, right, bottom;
    uint32_t draw_x, draw_y;
    int32_t *pattern_table;
    uint32_t rect[4];

    if (level <= 0)
        return 0;

    /* a full level picks one whole-surface draw instead of the dithered cells */
    if (level >= 0x100 && mode <= 3) {
        vtbl = FIELD(uint32_t, dst, 0);
        switch (mode) {
        case 0:
            return CALL_THIS(FIELD(uint32_t, vtbl, 0x0c), dst, surface, offx, offy, 0, 0, last);
        case 1:
            return CALL_THIS(FIELD(uint32_t, vtbl, 0x08), dst, surface, offx, offy, 0, 0, last);
        case 2:
            return CALL_THIS(FIELD(uint32_t, vtbl, 0x20), dst, surface, offx, offy, extra, 0, 0, last);
        case 3:
            return CALL_THIS(FIELD(uint32_t, vtbl, 0x4c), dst, surface, offx, offy, 0, 0, last);
        }
    }

    pattern_table = Wipe_DitherOrder;

    vtbl = FIELD(uint32_t, surface, 0);
    fn = FIELD(uint32_t, vtbl, 0x38);
    CALL_THIS(fn, surface, &src, &height);   /* the width goes into src's own slot */

    threshold = level >> 4;
    if (height <= 0)
        return 0;

    for (y = 0;;) {
        if ((int32_t)src > 0) {
            row_base = ((uint32_t)(y >> 1)) & 0xfffffffc;
            x = 0;
            do {
                width = (int32_t)src;
                dither_index = (((uint32_t)(x >> 3) & 3) + row_base) & 0x0f;
                dither = pattern_table[dither_index];

                if (dither <= threshold) {
                    left = x < 0 ? 0 : x;
                    top = y < 0 ? 0 : y;

                    left8 = (int32_t)((uint32_t)left + 8);
                    right = (left8 <= width) ? left8 : width;

                    top8 = (int32_t)((uint32_t)top + 8);
                    bottom = (top8 <= height) ? top8 : height;

                    WIN32(SetRect, rect, left, top, right, bottom);

                    draw_x = (uint32_t)left + offx;
                    draw_y = (uint32_t)top + offy;
                    vtbl = FIELD(uint32_t, dst, 0);
                    switch (mode) {
                    case 0:
                        fn = FIELD(uint32_t, vtbl, 0x0c);
                        CALL_THIS(fn, dst, surface, draw_x, draw_y, rect, 0, last);
                        break;
                    case 1:
                        fn = FIELD(uint32_t, vtbl, 0x08);
                        CALL_THIS(fn, dst, surface, draw_x, draw_y, rect, 0, last);
                        break;
                    case 2:
                        fn = FIELD(uint32_t, vtbl, 0x20);
                        CALL_THIS(fn, dst, surface, draw_x, draw_y, extra, rect, 0, last);
                        break;
                    case 3:
                        fn = FIELD(uint32_t, vtbl, 0x4c);
                        CALL_THIS(fn, dst, surface, draw_x, draw_y, rect, 0, last);
                        break;
                    }
                }

                x = (int32_t)((uint32_t)x + 8);
            } while (x < (int32_t)src);
        }

        y = (int32_t)((uint32_t)y + 8);
        if (!(y < height))
            break;
    }

    return 0;
}
