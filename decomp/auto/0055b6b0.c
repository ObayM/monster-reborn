#include "../decomp.h"

/* Tiled blit: queries the source object's size, walks 16-pixel cells using a LUT-derived height, and calls the blitter on p1. */
GAME_FN(0x55b6b0, CDECLCALL, uint32_t, sub_55b6b0,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, int32_t p5,
         uint32_t p6, uint32_t p7, uint32_t p8)) {
    uint8_t *g;
    uint32_t vt;
    uint32_t obj1;
    uint32_t table;
    uint32_t byteval;
    uint32_t idx;
    uint32_t t;
    uint32_t computed;
    int32_t width;
    int32_t height;
    int32_t row;
    int32_t y;
    int32_t size;
    int32_t x;
    int32_t x_slot;
    int32_t top;
    int32_t wslice;
    int32_t right;
    int32_t bottom;

    obj1 = p1;

    if (p5 <= 0) {
        return 0;
    }

    if ((uint32_t)p5 >= 0x100u && p6 <= 3u) {
        vt = FIELD(uint32_t, (void *)obj1, 0);
        switch (p6) {
        case 0:
            return CALL_THIS(FIELD(uint32_t, (void *)vt, 0x0c), (void *)obj1,
                             p2, p3, p4, 0u, 0u, p8);
        case 1:
            return CALL_THIS(FIELD(uint32_t, (void *)vt, 0x08), (void *)obj1,
                             p2, p3, p4, 0u, 0u, p8);
        case 2:
            return CALL_THIS(FIELD(uint32_t, (void *)vt, 0x20), (void *)obj1,
                             p2, p3, p4, p7, 0u, 0u, p8);
        case 3:
            return CALL_THIS(FIELD(uint32_t, (void *)vt, 0x4c), (void *)obj1,
                             p2, p3, p4, 0u, 0u, p8);
        }
    }

    g = (uint8_t *)guest_frame();

    vt = FIELD(uint32_t, (void *)p2, 0);
    CALL_THIS(FIELD(uint32_t, (void *)vt, 0x38), (void *)p2,
              (uint32_t)(g + 0x04), (uint32_t)(g + 0x0c));
    CALL_CDECL(0x558bc0);

    height = (int32_t)FIELD(uint32_t, g, 0x0c);
    FIELD(uint32_t, g, 0x10) = 0u;
    if (height <= 0) {
        return 0;
    }

    width = (int32_t)FIELD(uint32_t, g, 0x04);
    FIELD(uint32_t, g, 0x08) = 0u;

    for (;;) {
        FIELD(uint32_t, g, 0x2c) = 0u;

        if (width > 0) {
            x_slot = 0;
            for (;;) {
                row = (int32_t)FIELD(uint32_t, g, 0x08);
                FIELD(uint32_t, g, 0x14) = (uint32_t)row;

                idx = (((uint32_t)(x_slot >> 3) + (uint32_t)row) & 0xffu);
                table = GAME_VAR(uint32_t, 0x00a52eb4);
                byteval = (uint32_t)FIELD(uint8_t, (void *)table, idx);

                t = (byteval >> 1) + (uint32_t)p5;
                size = (int32_t)((uint32_t)((int32_t)t >> 3) - 16u);

                if (size > 0) {
                    if (size > 16) {
                        size = 16;
                    }

                    top = (int32_t)FIELD(uint32_t, g, 0x10);
                    FIELD(uint32_t, g, 0x14) = 0x10u;

                    x = x_slot;
                    if (x < 0) {
                        x = 0;
                    }

                    row = (int32_t)FIELD(uint32_t, g, 0x08);
                    if (row < 0) {
                        top = 0;
                    }

                    if ((int32_t)((uint32_t)x + 16u) <= width) {
                        wslice = (int32_t)FIELD(uint32_t, g, 0x14);
                    } else {
                        wslice = (int32_t)((uint32_t)width - (uint32_t)x);
                    }

                    if ((int32_t)((uint32_t)top + (uint32_t)size) <= height) {
                        bottom = (int32_t)((uint32_t)top + (uint32_t)size);
                    } else {
                        bottom = height;
                    }

                    right = (int32_t)((uint32_t)wslice + (uint32_t)x);

                    CALL_STD(GAME_VAR(uint32_t, 0x005da2ac),
                             (uint32_t)(g + 0x18),
                             (uint32_t)x,
                             (uint32_t)top,
                             (uint32_t)right,
                             (uint32_t)bottom);

                    if (p6 <= 3u) {
                        vt = FIELD(uint32_t, (void *)obj1, 0);
                        computed = ((uint32_t)top - (uint32_t)size) + p4 + 0x10u;

                        switch (p6) {
                        case 0:
                            CALL_THIS(FIELD(uint32_t, (void *)vt, 0x0c), (void *)obj1,
                                      p2, (uint32_t)x + p3, computed,
                                      (uint32_t)(g + 0x18), 0u, p8);
                            break;
                        case 1:
                            CALL_THIS(FIELD(uint32_t, (void *)vt, 0x08), (void *)obj1,
                                      p2, (uint32_t)x + p3, computed,
                                      (uint32_t)(g + 0x18), 0u, p8);
                            break;
                        case 2:
                            CALL_THIS(FIELD(uint32_t, (void *)vt, 0x20), (void *)obj1,
                                      p2, (uint32_t)x + p3, computed, p7,
                                      (uint32_t)(g + 0x18), 0u, p8);
                            break;
                        case 3:
                            CALL_THIS(FIELD(uint32_t, (void *)vt, 0x4c), (void *)obj1,
                                      p2, (uint32_t)x + p3, computed,
                                      (uint32_t)(g + 0x18), 0u, p8);
                            break;
                        }
                    }
                }

                width = (int32_t)FIELD(uint32_t, g, 0x04);
                x_slot = (int32_t)(FIELD(uint32_t, g, 0x2c) + 16u);
                FIELD(uint32_t, g, 0x2c) = (uint32_t)x_slot;

                if (!(x_slot < width)) {
                    break;
                }
            }
        }

        y = (int32_t)(FIELD(uint32_t, g, 0x10) + 16u);
        row = (int32_t)(FIELD(uint32_t, g, 0x08) + 0xd0u);
        height = (int32_t)FIELD(uint32_t, g, 0x0c);

        FIELD(uint32_t, g, 0x10) = (uint32_t)y;
        FIELD(uint32_t, g, 0x08) = (uint32_t)row;

        if (!(y < height)) {
            break;
        }
    }

    return 0;
}
