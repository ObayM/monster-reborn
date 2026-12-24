#include "../decomp.h"

/* draws a randomized grid of rectangles between two game objects */
GAME_FN(0x54f950, CDECLCALL, uint32_t, DrawPatternRects_54f950,
        (uint32_t dst, uint32_t src, uint32_t offX, uint32_t offY,
         int32_t score, uint32_t mode, uint32_t extra, uint32_t last))
{
    if (score <= 0) {
        return 0;
    }

    if (score >= 0x100 && mode <= 3u) {
        uint32_t dstVt = *(uint32_t *)dst;

        switch (mode) {
        case 0:
            return CALL_THIS(*(uint32_t *)(dstVt + 0x0c), dst,
                             src, offX, offY, 0u, 0u, last);
        case 1:
            return CALL_THIS(*(uint32_t *)(dstVt + 0x08), dst,
                             src, offX, offY, 0u, 0u, last);
        case 2:
            return CALL_THIS(*(uint32_t *)(dstVt + 0x20), dst,
                             src, offX, offY, extra, 0u, 0u, last);
        case 3:
            return CALL_THIS(*(uint32_t *)(dstVt + 0x4c), dst,
                             src, offX, offY, 0u, 0u, last);
        }
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    *(uint32_t *)(frame + 0x20) = dst;
    *(uint32_t *)(frame + 0x24) = src;
    *(uint32_t *)(frame + 0x28) = offX;
    *(uint32_t *)(frame + 0x2c) = offY;
    *(int32_t  *)(frame + 0x30) = score;
    *(uint32_t *)(frame + 0x34) = mode;
    *(uint32_t *)(frame + 0x38) = extra;
    *(uint32_t *)(frame + 0x3c) = last;
    *(int32_t  *)(frame + 0x04) = 0;

    uint32_t srcObj = *(uint32_t *)(frame + 0x24);
    uint32_t srcVt = *(uint32_t *)srcObj;
    CALL_THIS(*(uint32_t *)(srcVt + 0x38), srcObj,
              (uint32_t)(frame + 0x24), (uint32_t)(frame + 0x04));

    int32_t height = *(int32_t *)(frame + 0x04);
    *(int32_t *)(frame + 0x00) = 0;
    if (height <= 0) {
        return 0;
    }

    uint32_t dstObj = *(uint32_t *)(frame + 0x20);

    for (;;) {
        *(uint32_t *)(frame + 0x20) = 0;
        int32_t w = *(int32_t *)(frame + 0x24);

        if (w > 0) {
            int32_t x = 0;

            for (;;) {
                uint32_t rv = CALL_CDECL(0x5c3c02);
                int32_t wNow = *(int32_t *)(frame + 0x24);
                int32_t rbyte = (int32_t)(rv & 0xffu);
                int32_t num = (int32_t)((uint32_t)x << 8);
                int32_t q = num / wNow;
                int32_t scoreNow = *(int32_t *)(frame + 0x30);
                int32_t limit = (int32_t)((uint32_t)scoreNow * 2u - 0x100u);
                int32_t thresh = (int32_t)((uint32_t)q + (uint32_t)limit);

                if (rbyte <= thresh) {
                    int32_t xSlot = *(int32_t *)(frame + 0x20);
                    int32_t top = *(int32_t *)(frame + 0x00);
                    int32_t left = (xSlot < 0) ? 0 : x;

                    if (top < 0) {
                        top = 0;
                    }

                    *(uint32_t *)(frame + 0x08) = 4;
                    int32_t rectW = 4;
                    int32_t rectH = 2;

                    if (left + 4 > wNow) {
                        rectW = wNow - left;
                        *(uint32_t *)(frame + 0x08) = (uint32_t)rectW;
                    }

                    int32_t heightNow = *(int32_t *)(frame + 0x04);
                    if (top + 2 > heightNow) {
                        rectH = heightNow - top;
                    }

                    int32_t right = left + rectW;
                    int32_t bottom = top + rectH;

                    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                             (uint32_t)(frame + 0x0c),
                             (uint32_t)left,
                             (uint32_t)top,
                             (uint32_t)right,
                             (uint32_t)bottom);

                    uint32_t m = *(uint32_t *)(frame + 0x34);
                    if (m <= 3u) {
                        int32_t offYNow = *(int32_t *)(frame + 0x2c);
                        int32_t offXNow = *(int32_t *)(frame + 0x28);
                        uint32_t drawX = (uint32_t)(left + offXNow);
                        uint32_t drawY = (uint32_t)(top + offYNow);
                        uint32_t lastNow = *(uint32_t *)(frame + 0x3c);
                        uint32_t extraNow = *(uint32_t *)(frame + 0x38);
                        uint32_t dstVt = *(uint32_t *)dstObj;

                        switch (m) {
                        case 0:
                            CALL_THIS(*(uint32_t *)(dstVt + 0x0c), dstObj,
                                      srcObj, drawX, drawY,
                                      (uint32_t)(frame + 0x0c), 0u, lastNow);
                            break;
                        case 1:
                            CALL_THIS(*(uint32_t *)(dstVt + 0x08), dstObj,
                                      srcObj, drawX, drawY,
                                      (uint32_t)(frame + 0x0c), 0u, lastNow);
                            break;
                        case 2:
                            CALL_THIS(*(uint32_t *)(dstVt + 0x20), dstObj,
                                      srcObj, drawX, drawY, extraNow,
                                      (uint32_t)(frame + 0x0c), 0u, lastNow);
                            break;
                        case 3:
                            CALL_THIS(*(uint32_t *)(dstVt + 0x4c), dstObj,
                                      srcObj, drawX, drawY,
                                      (uint32_t)(frame + 0x0c), 0u, lastNow);
                            break;
                        }
                    }
                }

                x = *(int32_t *)(frame + 0x20);
                x += 4;
                *(int32_t *)(frame + 0x20) = x;

                int32_t wEnd = *(int32_t *)(frame + 0x24);
                if (x >= wEnd) {
                    break;
                }
            }
        }

        int32_t y = *(int32_t *)(frame + 0x00);
        int32_t h = *(int32_t *)(frame + 0x04);
        y += 2;
        *(int32_t *)(frame + 0x00) = y;
        if (y >= h) {
            break;
        }
    }

    return 0;
}
