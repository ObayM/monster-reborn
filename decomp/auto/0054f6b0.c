#include "../decomp.h"

/* draws a source surface into a destination in randomized 4x2 tiles */
GAME_FN(0x54f6b0, CDECLCALL, uint32_t, Wipe_SpecksSideways,
        (uint32_t target, uint32_t source, int32_t offsetX, int32_t offsetY,
         int32_t density, uint32_t mode, uint32_t extra, uint32_t last))
{
    uint32_t vtbl;
    uint32_t targetObj;
    uint32_t sourceObj;
    int32_t height, x, y, cw;
    uint32_t rect[4];

    if (density <= 0) {
        return 0;
    }

    /* at full density a plain blit of the whole surface does */
    if (density >= 0x100 && mode <= 3u) {
        vtbl = *(uint32_t *)target;
        switch (mode) {
        case 0:
            return CALL_THIS(((uint32_t *)vtbl)[0x0c / 4], target,
                             source, (uint32_t)offsetX, (uint32_t)offsetY,
                             0u, 0u, last);
        case 1:
            return CALL_THIS(((uint32_t *)vtbl)[0x08 / 4], target,
                             source, (uint32_t)offsetX, (uint32_t)offsetY,
                             0u, 0u, last);
        case 2:
            return CALL_THIS(((uint32_t *)vtbl)[0x20 / 4], target,
                             source, (uint32_t)offsetX, (uint32_t)offsetY,
                             extra, 0u, 0u, last);
        case 3:
            return CALL_THIS(((uint32_t *)vtbl)[0x4c / 4], target,
                             source, (uint32_t)offsetX, (uint32_t)offsetY,
                             0u, 0u, last);
        }
    }

    targetObj = target;
    sourceObj = source;

    vtbl = *(uint32_t *)sourceObj;
    /* the size call leaves the width in the source parameter's slot */
    CALL_THIS(((uint32_t *)vtbl)[0x38 / 4], sourceObj, &source, &height);

    y = 0;
    if (height <= 0) {
        return 0;
    }

    for (;;) {
        x = 0;

        if ((int32_t)source > 0) {
            for (;;) {
                uint32_t rnd;
                int32_t width;
                int32_t numerator;
                int32_t quotient;
                int32_t densityTerm;
                int32_t threshold;

                rnd = CALL(Rand_Next) & 0xffu;
                width = (int32_t)source;

                numerator = (int32_t)((((uint32_t)width - (uint32_t)x) - 1u) << 8);
                quotient = numerator / width;
                densityTerm = (int32_t)((uint32_t)density * 2u - 0x100u);
                threshold = (int32_t)((uint32_t)quotient + (uint32_t)densityTerm);

                if ((int32_t)rnd <= threshold) {
                    int32_t left;
                    int32_t top;
                    int32_t h;
                    int32_t clippedWidth;
                    int32_t clippedHeight;
                    int32_t right;
                    int32_t bottom;
                    uint32_t drawLeft;
                    uint32_t drawTop;

                    cw = 4;

                    left = x;
                    if (left < 0) {
                        left = 0;
                    }
                    top = y;
                    if (top < 0) {
                        top = 0;
                    }

                    if ((int32_t)((uint32_t)left + 4u) > width) {
                        cw = (int32_t)((uint32_t)width - (uint32_t)left);
                    }

                    h = height;
                    clippedHeight = 2;
                    if ((int32_t)((uint32_t)top + 2u) > h) {
                        clippedHeight = (int32_t)((uint32_t)h - (uint32_t)top);
                    }

                    clippedWidth = cw;
                    bottom = (int32_t)((uint32_t)top + (uint32_t)clippedHeight);
                    right = (int32_t)((uint32_t)left + (uint32_t)clippedWidth);

                    WIN32(SetRect,
                             rect,
                             (uint32_t)left, (uint32_t)top,
                             (uint32_t)right, (uint32_t)bottom);

                    drawLeft = (uint32_t)left + (uint32_t)offsetX;
                    drawTop = (uint32_t)top + (uint32_t)offsetY;

                    switch (mode) {
                    case 0: {
                        uint32_t targetVtbl = *(uint32_t *)targetObj;
                        CALL_THIS(((uint32_t *)targetVtbl)[0x0c / 4], targetObj,
                                  sourceObj, drawLeft, drawTop,
                                  rect, 0u, last);
                        break;
                    }
                    case 1: {
                        uint32_t targetVtbl = *(uint32_t *)targetObj;
                        CALL_THIS(((uint32_t *)targetVtbl)[0x08 / 4], targetObj,
                                  sourceObj, drawLeft, drawTop,
                                  rect, 0u, last);
                        break;
                    }
                    case 2: {
                        uint32_t targetVtbl = *(uint32_t *)targetObj;
                        CALL_THIS(((uint32_t *)targetVtbl)[0x20 / 4], targetObj,
                                  sourceObj, drawLeft, drawTop, extra,
                                  rect, 0u, last);
                        break;
                    }
                    case 3: {
                        uint32_t targetVtbl = *(uint32_t *)targetObj;
                        CALL_THIS(((uint32_t *)targetVtbl)[0x4c / 4], targetObj,
                                  sourceObj, drawLeft, drawTop,
                                  rect, 0u, last);
                        break;
                    }
                    }
                }

                x = (int32_t)((uint32_t)x + 4u);
                if (!(x < (int32_t)source)) {
                    break;
                }
            }
        }

        y = (int32_t)((uint32_t)y + 2u);
        if (!(y < height)) {
            break;
        }
    }

    return 0;
}
