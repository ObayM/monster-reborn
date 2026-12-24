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

    /* the src and dst argument slots become the width and the x counter */
    uint32_t srcObj = src;
    uint32_t dstObj = dst;
    int32_t h, y;
    uint32_t rect[4];
    CALL_THIS(*(uint32_t *)(*(uint32_t *)srcObj + 0x38), srcObj, &src, &h);

    y = 0;
    if (h <= 0) {
        return 0;
    }

    int32_t w = (int32_t)src;
    do {
        dst = 0;
        if (w > 0) {
            do {
                uint32_t rv = CALL_CDECL(0x5c3c02);
                w = (int32_t)src;
                int32_t q = (int32_t)(dst << 8) / w;
                int32_t limit = (int32_t)((uint32_t)score * 2u - 0x100u);

                if ((int32_t)(rv & 0xffu) <= (int32_t)((uint32_t)q + (uint32_t)limit)) {
                    int32_t left = (int32_t)dst < 0 ? 0 : (int32_t)dst;
                    int32_t top = y < 0 ? 0 : y;
                    int32_t rectW = left + 4 > w ? w - left : 4;
                    int32_t rectH = top + 2 > h ? h - top : 2;

                    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, left, top, left + rectW, top + rectH);

                    uint32_t x = (uint32_t)left + offX;
                    uint32_t yy = (uint32_t)top + offY;
                    switch (mode) {
                    case 0:
                        CALL_THIS(*(uint32_t *)(*(uint32_t *)dstObj + 0x0c), dstObj,
                                  srcObj, x, yy, rect, 0u, last);
                        break;
                    case 1:
                        CALL_THIS(*(uint32_t *)(*(uint32_t *)dstObj + 0x08), dstObj,
                                  srcObj, x, yy, rect, 0u, last);
                        break;
                    case 2:
                        CALL_THIS(*(uint32_t *)(*(uint32_t *)dstObj + 0x20), dstObj,
                                  srcObj, x, yy, extra, rect, 0u, last);
                        break;
                    case 3:
                        CALL_THIS(*(uint32_t *)(*(uint32_t *)dstObj + 0x4c), dstObj,
                                  srcObj, x, yy, rect, 0u, last);
                        break;
                    }
                    w = (int32_t)src;
                }

                dst += 4;
            } while ((int32_t)dst < w);
        }
        y += 2;
    } while (y < h);

    return 0;
}
