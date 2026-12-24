#include "../decomp.h"

/* blits clipped 8x8 pattern cells through an object's virtual draw methods */
GAME_FN(0x556720, CDECLCALL, uint32_t, Tile_DrawPattern_556720,
        (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, int32_t a5,
         uint32_t a6, uint32_t a7, uint32_t a8))
{
    uint32_t obj1 = a1;
    uint32_t obj2 = a2;
    uint32_t offx = a3;
    uint32_t offy = a4;
    int32_t val = a5;
    uint32_t mode = a6;
    uint32_t extra = a7;
    uint32_t last = a8;
    uint32_t vtbl, fn, idx, localB;
    int32_t height, width, threshold, tv;
    int32_t x, y, left, top, lp8, tp8, right, bottom;
    uint32_t draw_x, draw_y;
    int32_t *pattern_table;
    uint32_t rect[4];

    if (val <= 0)
        return 0;

    if (val >= 0x100 && mode <= 3u) {
        vtbl = *(uint32_t *)(uint8_t *)obj1;
        switch (mode) {
        case 0:
            fn = *(uint32_t *)(uint8_t *)(vtbl + 0x0c);
            return CALL_THIS(fn, obj1, obj2, offx, offy, 0u, 0u, last);
        case 1:
            fn = *(uint32_t *)(uint8_t *)(vtbl + 0x08);
            return CALL_THIS(fn, obj1, obj2, offx, offy, 0u, 0u, last);
        case 2:
            fn = *(uint32_t *)(uint8_t *)(vtbl + 0x20);
            return CALL_THIS(fn, obj1, obj2, offx, offy, extra, 0u, 0u, last);
        case 3:
            fn = *(uint32_t *)(uint8_t *)(vtbl + 0x4c);
            return CALL_THIS(fn, obj1, obj2, offx, offy, 0u, 0u, last);
        }
    }

    pattern_table = &GAME_VAR(int32_t, 0x5ece1c);

    vtbl = *(uint32_t *)(uint8_t *)obj2;
    fn = *(uint32_t *)(uint8_t *)(vtbl + 0x38);
    CALL_THIS(fn, obj2, &a2, &height);   /* the width goes into a2's slot */

    threshold = val >> 4;
    if (height <= 0)
        return 0;

    for (y = 0;;) {
        if ((int32_t)a2 > 0) {
            localB = ((uint32_t)(y >> 1)) & 0xfffffffcu;
            x = 0;
            do {
                width = (int32_t)a2;
                idx = ((((uint32_t)(x >> 3) & 3u) + localB) & 0x0fu);
                tv = pattern_table[idx];

                if (tv <= threshold) {
                    left = x < 0 ? 0 : x;
                    top = y < 0 ? 0 : y;

                    lp8 = (int32_t)((uint32_t)left + 8u);
                    right = (lp8 <= width) ? lp8 : width;

                    tp8 = (int32_t)((uint32_t)top + 8u);
                    bottom = (tp8 <= height) ? tp8 : height;

                    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, left, top, right, bottom);

                    draw_x = (uint32_t)left + offx;
                    draw_y = (uint32_t)top + offy;
                    switch (mode) {
                    case 0:
                        vtbl = *(uint32_t *)(uint8_t *)obj1;
                        fn = *(uint32_t *)(uint8_t *)(vtbl + 0x0c);
                        CALL_THIS(fn, obj1, obj2, draw_x, draw_y, rect, 0u, last);
                        break;
                    case 1:
                        vtbl = *(uint32_t *)(uint8_t *)obj1;
                        fn = *(uint32_t *)(uint8_t *)(vtbl + 0x08);
                        CALL_THIS(fn, obj1, obj2, draw_x, draw_y, rect, 0u, last);
                        break;
                    case 2:
                        vtbl = *(uint32_t *)(uint8_t *)obj1;
                        fn = *(uint32_t *)(uint8_t *)(vtbl + 0x20);
                        CALL_THIS(fn, obj1, obj2, draw_x, draw_y, extra, rect, 0u, last);
                        break;
                    case 3:
                        vtbl = *(uint32_t *)(uint8_t *)obj1;
                        fn = *(uint32_t *)(uint8_t *)(vtbl + 0x4c);
                        CALL_THIS(fn, obj1, obj2, draw_x, draw_y, rect, 0u, last);
                        break;
                    }
                }

                x = (int32_t)((uint32_t)x + 8u);
            } while (x < (int32_t)a2);
        }

        y = (int32_t)((uint32_t)y + 8u);
        if (!(y < height))
            break;
    }

    return 0;
}
