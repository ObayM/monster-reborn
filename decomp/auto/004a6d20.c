#include "../decomp.h"

/* adds a rectangle to a list and, at the final index, merges the pair with the least bounding-box area increase */
GAME_FN(0x4a6d20, THISCALL, void, RectList_AddMerge_4a6d20,
        (uint8_t *self, int32_t p2, int32_t p3, int32_t p4, int32_t p5, int32_t p6))
{
    uint32_t bestI = ORIG_STACK(uint32_t, 0x1c);
    uint32_t bestArea = ORIG_STACK(uint32_t, 0x20);
    uint32_t bestBottom = ORIG_STACK(uint32_t, 0x24);
    uint32_t bestRight = ORIG_STACK(uint32_t, 0x28);
    uint32_t bestTop = ORIG_STACK(uint32_t, 0x2c);
    uint32_t bestLeft = ORIG_STACK(uint32_t, 0x30);
    uint32_t bestJ = ORIG_STACK(uint32_t, 0x34);
    int32_t bestCost;
    int32_t count;
    uint8_t *rectBase;
    uint8_t *areaBase;
    uint32_t rectStride;
    uint32_t areaStride;
    uint32_t newSize;
    uint32_t areaVal;

    if ((int32_t)FIELD(uint32_t, self, 0x38) < p6) {
        newSize = (uint32_t)p6 + 1u;
        CALL_THIS(0x4a7990, self + 4, newSize);
        CALL_THIS(0x4a7a10, self + 0x1c, newSize);
        FIELD(uint32_t, self, 0x38) = (uint32_t)p6;
    }

    count = (int32_t)FIELD(uint32_t, self, 0x34);
    rectStride = FIELD(uint32_t, self, 0x0c);
    rectBase = (uint8_t *)FIELD(uint32_t, self, 0x08);

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
             rectBase + rectStride * (uint32_t)count,
             p2, p3, p4, p5);

    areaVal = ((uint32_t)p4 - (uint32_t)p2) * ((uint32_t)p5 - (uint32_t)p3);
    areaStride = FIELD(uint32_t, self, 0x24);
    areaBase = (uint8_t *)FIELD(uint32_t, self, 0x20);
    *(uint32_t *)(areaBase + areaStride * (uint32_t)count) = areaVal;

    if (count != p6) {
        FIELD(uint32_t, self, 0x34) = FIELD(uint32_t, self, 0x34) + 1u;
        return;
    }

    bestCost = 0x7fffffff;

    if (count > 0) {
        int32_t limit = (int32_t)((uint32_t)count + 1u);
        int32_t i = 0;

        areaStride = FIELD(uint32_t, self, 0x24);
        areaBase = (uint8_t *)FIELD(uint32_t, self, 0x20);
        rectStride = FIELD(uint32_t, self, 0x0c);
        rectBase = (uint8_t *)FIELD(uint32_t, self, 0x08);

        while (i < count) {
            int32_t j = i + 1;

            if (j < limit) {
                do {
                    uint32_t offI = rectStride * (uint32_t)i;
                    uint32_t offJ = rectStride * (uint32_t)j;
                    uint32_t areaI = *(uint32_t *)(areaBase + areaStride * (uint32_t)i);
                    uint32_t areaJ = *(uint32_t *)(areaBase + areaStride * (uint32_t)j);
                    int32_t leftI = *(int32_t *)(rectBase + offI + 0);
                    int32_t leftJ = *(int32_t *)(rectBase + offJ + 0);
                    uint32_t minLeft = (leftI < leftJ) ? (uint32_t)leftI : (uint32_t)leftJ;
                    int32_t topI = *(int32_t *)(rectBase + offI + 4);
                    int32_t topJ = *(int32_t *)(rectBase + offJ + 4);
                    uint32_t minTop = (topI < topJ) ? (uint32_t)topI : (uint32_t)topJ;
                    int32_t rightI = *(int32_t *)(rectBase + offI + 8);
                    int32_t rightJ = *(int32_t *)(rectBase + offJ + 8);
                    uint32_t maxRight = (rightI <= rightJ) ? (uint32_t)rightJ : (uint32_t)rightI;
                    int32_t bottomI = *(int32_t *)(rectBase + offI + 12);
                    int32_t bottomJ = *(int32_t *)(rectBase + offJ + 12);
                    uint32_t maxBottom = (bottomI <= bottomJ) ? (uint32_t)bottomJ : (uint32_t)bottomI;
                    uint32_t bboxArea = (maxBottom - minTop) * (maxRight - minLeft);
                    uint32_t cost = bboxArea - areaJ - areaI;

                    if ((int32_t)cost < bestCost) {
                        bestCost = (int32_t)cost;
                        bestArea = bboxArea;
                        bestI = (uint32_t)i;
                        bestJ = (uint32_t)j;
                        bestLeft = minLeft;
                        bestTop = minTop;
                        bestRight = maxRight;
                        bestBottom = maxBottom;
                    }

                    j++;
                } while (j < limit);
            }

            i++;
        }
    }

    {
        uint32_t finalAreaStride = FIELD(uint32_t, self, 0x24);
        uint8_t *finalAreaBase = (uint8_t *)FIELD(uint32_t, self, 0x20);
        uint32_t finalRectStride = FIELD(uint32_t, self, 0x0c);
        uint8_t *finalRectBase = (uint8_t *)FIELD(uint32_t, self, 0x08);

        *(uint32_t *)(finalAreaBase + finalAreaStride * bestI) = bestArea;

        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                 finalRectBase + finalRectStride * bestI,
                 (int32_t)bestLeft, (int32_t)bestTop,
                 (int32_t)bestRight, (int32_t)bestBottom);

        if (bestJ != (uint32_t)count) {
            uint32_t copyAreaStride = FIELD(uint32_t, self, 0x24);
            uint8_t *copyAreaBase = (uint8_t *)FIELD(uint32_t, self, 0x20);
            uint32_t areaCount = *(uint32_t *)(copyAreaBase + copyAreaStride * (uint32_t)count);
            *(uint32_t *)(copyAreaBase + copyAreaStride * bestJ) = areaCount;

            {
                uint32_t copyRectStride = FIELD(uint32_t, self, 0x0c);
                uint8_t *copyRectBase = (uint8_t *)FIELD(uint32_t, self, 0x08);
                uint32_t src = copyRectStride * (uint32_t)count;
                uint32_t dst = copyRectStride * bestJ;
                uint32_t value;

                value = *(uint32_t *)(copyRectBase + src + 0);
                *(uint32_t *)(copyRectBase + dst + 0) = value;
                value = *(uint32_t *)(copyRectBase + src + 4);
                *(uint32_t *)(copyRectBase + dst + 4) = value;
                value = *(uint32_t *)(copyRectBase + src + 8);
                *(uint32_t *)(copyRectBase + dst + 8) = value;
                value = *(uint32_t *)(copyRectBase + src + 12);
                *(uint32_t *)(copyRectBase + dst + 12) = value;
            }
        }
    }
}
