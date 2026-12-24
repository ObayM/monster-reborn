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
    int32_t x, yreg, left, top, lp8, tp8, right, bottom, xnext, ynext;
    uint32_t draw_x, draw_y;
    int32_t *pattern_table;
    uint8_t *frame;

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

    frame = (uint8_t *)guest_frame();
    pattern_table = &GAME_VAR(int32_t, 0x5ece1c);

    vtbl = *(uint32_t *)(uint8_t *)obj2;
    fn = *(uint32_t *)(uint8_t *)(vtbl + 0x38);
    CALL_THIS(fn, obj2, (uint32_t)(frame + 0x2c), (uint32_t)(frame + 0x04));

    height = FIELD(int32_t, frame, 0x04);
    threshold = val >> 4;
    FIELD(int32_t, frame, 0x38) = 0;

    if (height <= 0)
        return 0;

    width = FIELD(int32_t, frame, 0x2c);

    for (;;) {
        FIELD(int32_t, frame, 0x28) = 0;

        if (width > 0) {
            yreg = FIELD(int32_t, frame, 0x38);
            localB = ((uint32_t)(yreg >> 1)) & 0xfffffffcu;

            for (;;) {
                x = FIELD(int32_t, frame, 0x28);
                yreg = FIELD(int32_t, frame, 0x38);

                idx = ((((uint32_t)(x >> 3) & 3u) + localB) & 0x0fu);
                tv = pattern_table[idx];

                if (tv <= threshold) {
                    left = x;
                    if (left < 0)
                        left = 0;

                    top = yreg;
                    if (top < 0)
                        top = 0;

                    lp8 = (int32_t)((uint32_t)left + 8u);
                    right = (lp8 <= width) ? lp8 : width;

                    tp8 = (int32_t)((uint32_t)top + 8u);
                    height = FIELD(int32_t, frame, 0x04);
                    bottom = (tp8 <= height) ? tp8 : height;

                    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                             (uint32_t)(frame + 0x14),
                             (uint32_t)left,
                             (uint32_t)top,
                             (uint32_t)right,
                             (uint32_t)bottom);

                    switch (mode) {
                    case 0:
                        vtbl = *(uint32_t *)(uint8_t *)obj1;
                        fn = *(uint32_t *)(uint8_t *)(vtbl + 0x0c);
                        draw_x = (uint32_t)left + offx;
                        draw_y = (uint32_t)top + offy;
                        CALL_THIS(fn, obj1, obj2, draw_x, draw_y,
                                  (uint32_t)(frame + 0x14), 0u, last);
                        break;
                    case 1:
                        vtbl = *(uint32_t *)(uint8_t *)obj1;
                        fn = *(uint32_t *)(uint8_t *)(vtbl + 0x08);
                        draw_x = (uint32_t)left + offx;
                        draw_y = (uint32_t)top + offy;
                        CALL_THIS(fn, obj1, obj2, draw_x, draw_y,
                                  (uint32_t)(frame + 0x14), 0u, last);
                        break;
                    case 2:
                        vtbl = *(uint32_t *)(uint8_t *)obj1;
                        fn = *(uint32_t *)(uint8_t *)(vtbl + 0x20);
                        draw_x = (uint32_t)left + offx;
                        draw_y = (uint32_t)top + offy;
                        CALL_THIS(fn, obj1, obj2, draw_x, draw_y, extra,
                                  (uint32_t)(frame + 0x14), 0u, last);
                        break;
                    case 3:
                        vtbl = *(uint32_t *)(uint8_t *)obj1;
                        fn = *(uint32_t *)(uint8_t *)(vtbl + 0x4c);
                        draw_x = (uint32_t)left + offx;
                        draw_y = (uint32_t)top + offy;
                        CALL_THIS(fn, obj1, obj2, draw_x, draw_y,
                                  (uint32_t)(frame + 0x14), 0u, last);
                        break;
                    }

                    width = FIELD(int32_t, frame, 0x2c);
                }

                xnext = (int32_t)((uint32_t)FIELD(int32_t, frame, 0x28) + 8u);
                FIELD(int32_t, frame, 0x28) = xnext;
                if (xnext < width)
                    continue;
                break;
            }
        }

        ynext = (int32_t)((uint32_t)FIELD(int32_t, frame, 0x38) + 8u);
        height = FIELD(int32_t, frame, 0x04);
        FIELD(int32_t, frame, 0x38) = ynext;
        if (ynext < height)
            continue;
        break;
    }

    return 0;
}
