#include "../decomp.h"

/* draws a source surface into a destination in randomized 4x2 tiles */
GAME_FN(0x54f6b0, CDECLCALL, uint32_t, Surface_DrawTiledRandom_54f6b0,
        (uint32_t arg0, uint32_t arg1, int32_t arg2, int32_t arg3,
         int32_t density, uint32_t mode, uint32_t extra, uint32_t last))
{
    uint8_t *frame;
    uint32_t vtbl;
    uint32_t targetObj;
    uint32_t sourceObj;
    int32_t height;

    if (density <= 0) {
        return 0;
    }

    if (density >= 0x100 && mode <= 3u) {
        vtbl = *(uint32_t *)arg0;
        switch (mode) {
        case 0:
            return CALL_THIS(((uint32_t *)vtbl)[0x0c / 4], arg0,
                             arg1, (uint32_t)arg2, (uint32_t)arg3,
                             0u, 0u, last);
        case 1:
            return CALL_THIS(((uint32_t *)vtbl)[0x08 / 4], arg0,
                             arg1, (uint32_t)arg2, (uint32_t)arg3,
                             0u, 0u, last);
        case 2:
            return CALL_THIS(((uint32_t *)vtbl)[0x20 / 4], arg0,
                             arg1, (uint32_t)arg2, (uint32_t)arg3,
                             extra, 0u, 0u, last);
        case 3:
            return CALL_THIS(((uint32_t *)vtbl)[0x4c / 4], arg0,
                             arg1, (uint32_t)arg2, (uint32_t)arg3,
                             0u, 0u, last);
        }
    }

    frame = (uint8_t *)guest_frame();
    targetObj = arg0;
    sourceObj = arg1;

    vtbl = *(uint32_t *)sourceObj;
    CALL_THIS(((uint32_t *)vtbl)[0x38 / 4], sourceObj,
              (uint32_t *)(frame + 0x24), (uint32_t *)(frame + 0x04));

    height = FIELD(int32_t, frame, 0x04);
    FIELD(int32_t, frame, 0x00) = 0;
    if (height <= 0) {
        return 0;
    }

    for (;;) {
        FIELD(int32_t, frame, 0x20) = 0;

        if (FIELD(int32_t, frame, 0x24) > 0) {
            for (;;) {
                uint32_t rnd;
                int32_t w;
                int32_t x;
                int32_t numerator;
                int32_t quotient;
                int32_t densityTerm;
                int32_t threshold;

                rnd = CALL_CDECL(0x5c3c02) & 0xffu;
                w = FIELD(int32_t, frame, 0x24);
                x = FIELD(int32_t, frame, 0x20);

                numerator = (int32_t)((((uint32_t)w - (uint32_t)x) - 1u) << 8);
                quotient = numerator / w;
                densityTerm = (int32_t)((uint32_t)density * 2u - 0x100u);
                threshold = (int32_t)((uint32_t)quotient + (uint32_t)densityTerm);

                if ((int32_t)rnd <= threshold) {
                    int32_t y;
                    int32_t left;
                    int32_t top;
                    int32_t h;
                    int32_t clippedWidth;
                    int32_t clippedHeight;
                    int32_t right;
                    int32_t bottom;
                    uint32_t drawLeft;
                    uint32_t drawTop;

                    y = FIELD(int32_t, frame, 0x00);
                    FIELD(int32_t, frame, 0x08) = 4;

                    left = x;
                    if (left < 0) {
                        left = 0;
                    }
                    top = y;
                    if (top < 0) {
                        top = 0;
                    }

                    if ((int32_t)((uint32_t)left + 4u) > w) {
                        FIELD(int32_t, frame, 0x08) =
                            (int32_t)((uint32_t)w - (uint32_t)left);
                    }

                    h = FIELD(int32_t, frame, 0x04);
                    clippedHeight = 2;
                    if ((int32_t)((uint32_t)top + 2u) > h) {
                        clippedHeight = (int32_t)((uint32_t)h - (uint32_t)top);
                    }

                    clippedWidth = FIELD(int32_t, frame, 0x08);
                    bottom = (int32_t)((uint32_t)top + (uint32_t)clippedHeight);
                    right = (int32_t)((uint32_t)left + (uint32_t)clippedWidth);

                    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                             (uint32_t)(frame + 0x0c),
                             (uint32_t)left, (uint32_t)top,
                             (uint32_t)right, (uint32_t)bottom);

                    drawLeft = (uint32_t)left + (uint32_t)arg2;
                    drawTop = (uint32_t)top + (uint32_t)arg3;

                    switch (mode) {
                    case 0: {
                        uint32_t targetVtbl = *(uint32_t *)targetObj;
                        CALL_THIS(((uint32_t *)targetVtbl)[0x0c / 4], targetObj,
                                  sourceObj, drawLeft, drawTop,
                                  (uint32_t *)(frame + 0x0c), 0u, last);
                        break;
                    }
                    case 1: {
                        uint32_t targetVtbl = *(uint32_t *)targetObj;
                        CALL_THIS(((uint32_t *)targetVtbl)[0x08 / 4], targetObj,
                                  sourceObj, drawLeft, drawTop,
                                  (uint32_t *)(frame + 0x0c), 0u, last);
                        break;
                    }
                    case 2: {
                        uint32_t targetVtbl = *(uint32_t *)targetObj;
                        CALL_THIS(((uint32_t *)targetVtbl)[0x20 / 4], targetObj,
                                  sourceObj, drawLeft, drawTop, extra,
                                  (uint32_t *)(frame + 0x0c), 0u, last);
                        break;
                    }
                    case 3: {
                        uint32_t targetVtbl = *(uint32_t *)targetObj;
                        CALL_THIS(((uint32_t *)targetVtbl)[0x4c / 4], targetObj,
                                  sourceObj, drawLeft, drawTop,
                                  (uint32_t *)(frame + 0x0c), 0u, last);
                        break;
                    }
                    }
                }

                {
                    int32_t nextWidth = FIELD(int32_t, frame, 0x24);
                    int32_t nextX = (int32_t)((uint32_t)FIELD(int32_t, frame, 0x20) + 4u);
                    FIELD(int32_t, frame, 0x20) = nextX;
                    if (!(nextX < nextWidth)) {
                        break;
                    }
                }
            }
        }

        {
            int32_t nextY = (int32_t)((uint32_t)FIELD(int32_t, frame, 0x00) + 2u);
            FIELD(int32_t, frame, 0x00) = nextY;
            if (!(nextY < FIELD(int32_t, frame, 0x04))) {
                break;
            }
        }
    }

    return 0;
}
