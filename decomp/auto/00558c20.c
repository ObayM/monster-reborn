#include "../decomp.h"

static int32_t Sar8_558c20(int32_t v) {
    if (v >= 0) {
        return (int32_t)((uint32_t)v >> 8);
    }
    return (int32_t)~((uint32_t)(~v) >> 8);
}

/* draws a scaled patterned block through virtual surface methods */
GAME_FN(0x558c20, CDECLCALL, uint32_t, DrawPattern_558c20, (void *dstObj, void *srcObj, int32_t originX, int32_t originY, int32_t scaleAmt, uint32_t mode, uint32_t extra, uint32_t last)) {
    uint8_t *frame;
    uint32_t vtable;
    uint32_t fn;

    if (scaleAmt <= 0) {
        return 0;
    }

    if (scaleAmt >= 0x100 && mode <= 3u) {
        vtable = FIELD(uint32_t, dstObj, 0);
        switch (mode) {
        case 0:
            fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x0c);
            return CALL_THIS(fn, dstObj, srcObj, originX, originY, 0, 0, last);
        case 1:
            fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x08);
            return CALL_THIS(fn, dstObj, srcObj, originX, originY, 0, 0, last);
        case 2:
            fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x20);
            return CALL_THIS(fn, dstObj, srcObj, originX, originY, extra, 0, 0, last);
        case 3:
            fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x4c);
            return CALL_THIS(fn, dstObj, srcObj, originX, originY, 0, 0, last);
        }
    }

    frame = (uint8_t *)guest_frame();

    vtable = FIELD(uint32_t, srcObj, 0);
    fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x38);
    CALL_THIS(fn, srcObj, (void *)(frame + 0x10), (void *)(frame + 0x08));

    CALL_CDECL(0x558bc0);

    {
        int32_t width = FIELD(int32_t, frame, 0x10);
        int32_t height = FIELD(int32_t, frame, 0x08);
        int32_t sum = (int32_t)((uint32_t)width + (uint32_t)height);
        int32_t prod = (int32_t)((uint32_t)sum * (uint32_t)scaleAmt);
        int32_t scale = (int32_t)((uint32_t)sum - (uint32_t)Sar8_558c20(prod));

        if (height > 0) {
            int32_t y = 0;
            do {
                int32_t x = 0;

                if (width > 0) {
                    do {
                        int32_t xc;
                        int32_t yc;
                        int32_t xc4;
                        int32_t yc2;
                        int32_t ch;
                        int32_t tileWidth;
                        int32_t right;
                        int32_t bottom;

                        FIELD(int32_t, frame, 0x0c) = 4;
                        FIELD(int32_t, frame, 0x14) = 2;
                        FIELD(int32_t, frame, 0x3c) = x;
                        FIELD(int32_t, frame, 0x04) = y;

                        xc = x;
                        if (xc < 0) {
                            xc = 0;
                            FIELD(int32_t, frame, 0x3c) = 0;
                        }

                        yc = y;
                        if (yc < 0) {
                            yc = 0;
                            FIELD(int32_t, frame, 0x04) = 0;
                        }

                        xc4 = (int32_t)((uint32_t)xc + 4u);
                        if (xc4 > width) {
                            FIELD(int32_t, frame, 0x0c) =
                                (int32_t)((uint32_t)width - (uint32_t)xc);
                        }

                        yc2 = (int32_t)((uint32_t)yc + 2u);
                        if (yc2 > height) {
                            ch = (int32_t)((uint32_t)height - (uint32_t)yc);
                        } else {
                            ch = FIELD(int32_t, frame, 0x14);
                        }

                        tileWidth = FIELD(int32_t, frame, 0x0c);
                        right = (int32_t)((uint32_t)tileWidth + (uint32_t)xc);
                        bottom = (int32_t)((uint32_t)ch + (uint32_t)yc);

                        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                                 (void *)(frame + 0x18), xc, yc, right, bottom);

                        if (mode <= 3u) {
                            int32_t xcoord;
                            int32_t ycoord;
                            uint32_t sumxy;
                            uint32_t tableAddr;
                            uint8_t *tbl;

                            vtable = FIELD(uint32_t, dstObj, 0);
                            tableAddr = GAME_VAR(uint32_t, 0xa52eb4);
                            tbl = (uint8_t *)(uintptr_t)tableAddr;
                            sumxy = (uint32_t)x + (uint32_t)y;

                            {
                                int32_t t = (int32_t)tbl[(sumxy + 1u) & 0xffu];
                                int32_t off = Sar8_558c20(
                                    (int32_t)((uint32_t)t * (uint32_t)scale));
                                ycoord = (int32_t)((uint32_t)off +
                                                   (uint32_t)yc +
                                                   (uint32_t)originY);
                            }
                            {
                                int32_t t = (int32_t)tbl[sumxy & 0xffu];
                                int32_t off = Sar8_558c20(
                                    (int32_t)((uint32_t)t * (uint32_t)scale));
                                xcoord = (int32_t)((uint32_t)off +
                                                   (uint32_t)xc +
                                                   (uint32_t)originX);
                            }

                            switch (mode) {
                            case 0:
                                fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x0c);
                                CALL_THIS(fn, dstObj, srcObj, xcoord, ycoord,
                                          (void *)(frame + 0x18), 0, last);
                                break;
                            case 1:
                                fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x08);
                                CALL_THIS(fn, dstObj, srcObj, xcoord, ycoord,
                                          (void *)(frame + 0x18), 0, last);
                                break;
                            case 2:
                                fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x20);
                                CALL_THIS(fn, dstObj, srcObj, xcoord, ycoord,
                                          extra, (void *)(frame + 0x18), 0, last);
                                break;
                            case 3:
                                fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x4c);
                                CALL_THIS(fn, dstObj, srcObj, xcoord, ycoord,
                                          (void *)(frame + 0x18), 0, last);
                                break;
                            }
                        }

                        x = (int32_t)((uint32_t)x + 4u);
                    } while (x < width);
                }

                y = (int32_t)((uint32_t)y + 2u);
            } while (y < height);
        }
    }

    return 0;
}
