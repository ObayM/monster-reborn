#include "../types/rect_list.h"

/* When full, joins the two rectangles that grow the least. */
GAME_FN(0x4a6d20, THISCALL, void, RectList_Add,
        (RectList *self, int32_t left, int32_t top, int32_t right, int32_t bottom, int32_t maxCount))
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
    uint32_t area;

    if ((int32_t)self->merge_count < maxCount) {
        newSize = (uint32_t)maxCount + 1u;
        CALL(RectArray_Resize, &self->work, newSize);
        CALL(ScoreArray_Resize, &self->scores, newSize);
        self->merge_count = (uint32_t)maxCount;
    }

    count = (int32_t)self->count;
    rectStride = self->work.stride;
    rectBase = (uint8_t *)self->work.data;

    WIN32(SetRect, rectBase + rectStride * (uint32_t)count, left, top, right, bottom);

    area = ((uint32_t)right - (uint32_t)left) * ((uint32_t)bottom - (uint32_t)top);
    areaStride = self->scores.stride;
    areaBase = (uint8_t *)self->scores.data;
    *(uint32_t *)(areaBase + areaStride * (uint32_t)count) = area;

    if (count != maxCount) {
        self->count = self->count + 1u;
        return;
    }

    bestCost = 0x7fffffff;

    if (count > 0) {
        int32_t limit = (int32_t)((uint32_t)count + 1u);
        int32_t i = 0;

        areaStride = self->scores.stride;
        areaBase = (uint8_t *)self->scores.data;
        rectStride = self->work.stride;
        rectBase = (uint8_t *)self->work.data;

        while (i < count) {
            int32_t j = i + 1;

            if (j < limit) {
                do {
                    uint32_t offsetI = rectStride * (uint32_t)i;
                    uint32_t offsetJ = rectStride * (uint32_t)j;
                    uint32_t areaI = *(uint32_t *)(areaBase + areaStride * (uint32_t)i);
                    uint32_t areaJ = *(uint32_t *)(areaBase + areaStride * (uint32_t)j);
                    int32_t leftI = *(int32_t *)(rectBase + offsetI + 0);
                    int32_t leftJ = *(int32_t *)(rectBase + offsetJ + 0);
                    uint32_t minLeft = (leftI < leftJ) ? (uint32_t)leftI : (uint32_t)leftJ;
                    int32_t topI = *(int32_t *)(rectBase + offsetI + 4);
                    int32_t topJ = *(int32_t *)(rectBase + offsetJ + 4);
                    uint32_t minTop = (topI < topJ) ? (uint32_t)topI : (uint32_t)topJ;
                    int32_t rightI = *(int32_t *)(rectBase + offsetI + 8);
                    int32_t rightJ = *(int32_t *)(rectBase + offsetJ + 8);
                    uint32_t maxRight = (rightI <= rightJ) ? (uint32_t)rightJ : (uint32_t)rightI;
                    int32_t bottomI = *(int32_t *)(rectBase + offsetI + 12);
                    int32_t bottomJ = *(int32_t *)(rectBase + offsetJ + 12);
                    uint32_t maxBottom = (bottomI <= bottomJ) ? (uint32_t)bottomJ : (uint32_t)bottomI;
                    uint32_t unionArea = (maxBottom - minTop) * (maxRight - minLeft);
                    uint32_t cost = unionArea - areaJ - areaI;

                    if ((int32_t)cost < bestCost) {
                        bestCost = (int32_t)cost;
                        bestArea = unionArea;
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
        uint32_t finalAreaStride = self->scores.stride;
        uint8_t *finalAreaBase = (uint8_t *)self->scores.data;
        uint32_t finalRectStride = self->work.stride;
        uint8_t *finalRectBase = (uint8_t *)self->work.data;

        *(uint32_t *)(finalAreaBase + finalAreaStride * bestI) = bestArea;

        WIN32(SetRect,
              finalRectBase + finalRectStride * bestI,
              (int32_t)bestLeft, (int32_t)bestTop, (int32_t)bestRight, (int32_t)bestBottom);

        if (bestJ != (uint32_t)count) {
            uint32_t copyAreaStride = self->scores.stride;
            uint8_t *copyAreaBase = (uint8_t *)self->scores.data;
            uint32_t lastArea = *(uint32_t *)(copyAreaBase + copyAreaStride * (uint32_t)count);
            *(uint32_t *)(copyAreaBase + copyAreaStride * bestJ) = lastArea;

            {
                uint32_t copyRectStride = self->work.stride;
                uint8_t *copyRectBase = (uint8_t *)self->work.data;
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
