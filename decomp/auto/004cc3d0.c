#include "../decomp.h"

/* Clipped rectangle fill/blit dispatcher for the surface's current pixel mode. */
GAME_FN(0x4cc3d0, THISCALL, uint32_t, Surface_Mosaic, (uint8_t *self, int32_t param_2, int32_t param_3)) {
    if (param_2 == 0) {
        return 1;
    }
    if (CALL(Surface_Lock, self) != 0) {
        return 1;
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    switch (*(int32_t *)(self + 0x74)) {
    case 3:
    case 4: {
        int32_t *rectOut = (int32_t *)(frame + 0x5c);
        uint32_t rp = CALL(Canvas_ClipRect, self + 0x0c, rectOut,
                                (void *)(uintptr_t)(uint32_t)param_3);
        int32_t *r = (int32_t *)(uintptr_t)rp;
        int32_t x1 = r[0];
        int32_t y1 = r[1];
        int32_t x2 = r[2];
        int32_t y2 = r[3];
        int32_t stride = *(int32_t *)(self + 0x14);
        uint32_t base = *(uint32_t *)(self + 0x10);

        if (y1 < y2) {
            uint32_t rowOff = (uint32_t)y1 * (uint32_t)stride;
            uint32_t rowAdv = (uint32_t)stride * (uint32_t)param_2;
            int32_t negStep = (int32_t)(0u - (uint32_t)param_2);
            int32_t remH = (int32_t)((uint32_t)y2 - (uint32_t)y1);
            int32_t curY = y1;
            uint32_t step2 = (uint32_t)param_2 * 2u;

            for (;;) {
                int32_t yNext = (int32_t)((uint32_t)curY + (uint32_t)param_2);
                int32_t h = (yNext > y2) ? remH : param_2;

                if (x1 < x2) {
                    int32_t remW = (int32_t)((uint32_t)x2 - (uint32_t)x1);
                    uint32_t ptr = base + rowOff + (uint32_t)x1 * 2u;
                    int32_t curX = x1;

                    for (;;) {
                        int32_t xNext = (int32_t)((uint32_t)curX + (uint32_t)param_2);
                        int32_t w = (xNext > x2) ? remW : param_2;
                        uint16_t val = *(volatile uint16_t *)(uintptr_t)ptr;

                        if (h > 0) {
                            uint32_t rowPtr = ptr;
                            int32_t rcnt = h;
                            do {
                                uint32_t p = rowPtr;
                                if (w > 0) {
                                    int32_t ccnt = w;
                                    do {
                                        *(volatile uint16_t *)(uintptr_t)p = val;
                                        p += 2u;
                                    } while (--ccnt != 0);
                                }
                                rowPtr = (uint32_t)((uint32_t)rowPtr + (uint32_t)stride);
                            } while (--rcnt != 0);
                        }

                        curX = xNext;
                        remW = (int32_t)((uint32_t)remW + (uint32_t)negStep);
                        ptr = (uint32_t)((uint32_t)ptr + step2);
                        if (!(curX < x2)) {
                            break;
                        }
                    }
                }

                curY = yNext;
                remH = (int32_t)((uint32_t)remH + (uint32_t)negStep);
                rowOff = (uint32_t)((uint32_t)rowOff + rowAdv);
                if (!(curY < y2)) {
                    break;
                }
            }
        }
        break;
    }

    case 5: {
        int32_t *rectOut = (int32_t *)(frame + 0x5c);
        uint32_t rp = CALL(Canvas_ClipRect, self + 0x0c, rectOut,
                                (void *)(uintptr_t)(uint32_t)param_3);
        int32_t *r = (int32_t *)(uintptr_t)rp;
        int32_t x1 = r[0];
        int32_t y1 = r[1];
        int32_t x2 = r[2];
        int32_t y2 = r[3];
        int32_t stride = *(int32_t *)(self + 0x14);
        uint32_t base = *(uint32_t *)(self + 0x10);

        if (y1 < y2) {
            uint32_t rowOff = (uint32_t)y1 * (uint32_t)stride;
            uint32_t rowAdv = (uint32_t)stride * (uint32_t)param_2;
            int32_t negStep = (int32_t)(0u - (uint32_t)param_2);
            int32_t remH = (int32_t)((uint32_t)y2 - (uint32_t)y1);
            int32_t curY = y1;
            uint32_t step3 = (uint32_t)param_2 * 3u;
            uint8_t *triple = frame + 0x3c;

            for (;;) {
                int32_t yNext = (int32_t)((uint32_t)curY + (uint32_t)param_2);
                int32_t h = (yNext > y2) ? remH : param_2;

                if (x1 < x2) {
                    int32_t remW = (int32_t)((uint32_t)x2 - (uint32_t)x1);
                    uint32_t ptr = base + rowOff + (uint32_t)x1 * 3u;
                    int32_t curX = x1;

                    for (;;) {
                        int32_t xNext = (int32_t)((uint32_t)curX + (uint32_t)param_2);
                        int32_t w = (xNext > x2) ? remW : param_2;

                        CALL(Pixel24_Copy, triple, (void *)(uintptr_t)ptr);

                        if (h > 0) {
                            uint32_t rowPtr = ptr;
                            int32_t rcnt = h;
                            do {
                                if (w > 0) {
                                    uint32_t dest = rowPtr;
                                    int32_t ccnt = w;
                                    do {
                                        CALL(Pixel24_Copy, (void *)(uintptr_t)dest, triple);
                                        dest += 3u;
                                    } while (--ccnt != 0);
                                }
                                rowPtr = (uint32_t)((uint32_t)rowPtr + (uint32_t)stride);
                            } while (--rcnt != 0);
                        }

                        curX = xNext;
                        remW = (int32_t)((uint32_t)remW + (uint32_t)negStep);
                        ptr = (uint32_t)((uint32_t)ptr + step3);
                        if (!(curX < x2)) {
                            break;
                        }
                    }
                }

                curY = yNext;
                remH = (int32_t)((uint32_t)remH + (uint32_t)negStep);
                rowOff = (uint32_t)((uint32_t)rowOff + rowAdv);
                if (!(curY < y2)) {
                    break;
                }
            }
        }
        break;
    }

    case 6: {
        uint32_t packed = (uint32_t)param_3 & 0x00FFFFFFu;
        CALL(Surface_MosaicRect24, packed, self + 0x0c, (uint32_t)param_2, (uint32_t)param_3);
        break;
    }

    case 7:
    case 8:
    case 12:
    case 13:
        CALL(Surface_MosaicRect32, (uint32_t)param_3, self + 0x0c,
                   (uint32_t)param_2, (uint32_t)param_3);
        break;

    case 10:
    case 11:
        CALL(Surface_MosaicRect24In32, (uint32_t)param_3, self + 0x0c,
                   (uint32_t)param_2, (uint32_t)param_3);
        break;

    default:
        break;
    }

    CALL(Surface_Unlock, self);
    return 0;
}
