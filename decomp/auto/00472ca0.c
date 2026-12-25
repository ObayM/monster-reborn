#include "../decomp.h"

/* updates several UI/list entries tied to the argument object */
GAME_FN(0x472ca0, THISCALL, uint32_t, ListScreen_DrawContents, (uint8_t *self, uint8_t *arg)) {
    uint32_t slot10 = 0;
    uint32_t slot14 = 0;
    uint32_t slot5c = 0;
    uint32_t slot20 = 0;
    uint32_t slot24 = 0;
    uint32_t rect1[4];
    uint32_t bufA[4];
    uint32_t bufB[4];

    slot10 = 0;

    uint32_t vt;
    uint8_t *obj60 = *(uint8_t **)(self + 0x60);
    vt = *(uint32_t *)obj60;
    CALL_THIS(*(uint32_t *)vt, obj60, &slot10);

    uint32_t idx = slot10;
    uint8_t *mem10 = self + 0x10;
    vt = *(uint32_t *)mem10;
    CALL_THIS(*(uint32_t *)(vt + 8u), mem10, idx, 0xffffffffu);

    uint8_t *arr38 = *(uint8_t **)(self + 0x38);
    *(uint32_t *)(arr38 + idx * 4u) = 0;

    uint8_t *arr70 = *(uint8_t **)(self + 0x70);
    uint8_t *entryObj = *(uint8_t **)(arr70 + idx * 8u + 4u);
    uint32_t vtArg = *(uint32_t *)arg;
    CALL_THIS(*(uint32_t *)(vtArg + 0xcu), arg, entryObj, 0u, 0u, 0u, 0u, 0u);

    uint8_t *memf0 = self + 0xf0;
    vt = *(uint32_t *)memf0;
    CALL_THIS(*(uint32_t *)(vt + 0x14u), memf0, arg);

    uint8_t *memf84 = self + 0xf84;
    vt = *(uint32_t *)memf84;
    uint8_t *retPtr = (uint8_t *)CALL_THIS(*(uint32_t *)(vt + 8u), memf84);
    uint8_t *src = retPtr + 0x18;
    rect1[0] = *(uint32_t *)(src + 0u);
    rect1[1] = *(uint32_t *)(src + 4u);
    rect1[2] = *(uint32_t *)(src + 8u);
    rect1[3] = *(uint32_t *)(src + 12u);

    vt = *(uint32_t *)memf0;
    uint32_t cur = CALL_THIS(*(uint32_t *)(vt + 0x2cu), memf0);
    uint32_t prod = cur * 17u;
    rect1[1] = prod;
    uint32_t limit34 = prod + 0x66u;
    if ((int32_t)rect1[3] >= (int32_t)limit34) {
        rect1[3] = limit34;
    }
    if ((int32_t)rect1[2] >= 0xe4) {
        rect1[2] = 0xe4u;
    }

    vt = *(uint32_t *)memf84;
    uint32_t savedArgVt = *(uint32_t *)arg;
    uint32_t f84Result = CALL_THIS(*(uint32_t *)(vt + 8u), memf84);
    CALL_THIS(*(uint32_t *)(savedArgVt + 0x4cu), arg, f84Result, 0x3cu, 0x4cu, rect1, 0u, 0u);

    if (*(int32_t *)(self + 0x268) != -1) {
        vt = *(uint32_t *)memf0;
        uint32_t cur1 = CALL_THIS(*(uint32_t *)(vt + 0x2cu), memf0);
        uint32_t oldIndex1 = *(uint32_t *)(self + 0x268);
        if ((int32_t)(oldIndex1 - cur1) >= 0) {
            uint32_t savedIndex = *(uint32_t *)(self + 0x268);
            vt = *(uint32_t *)memf0;
            uint32_t cur2 = CALL_THIS(*(uint32_t *)(vt + 0x2cu), memf0);
            if ((int32_t)(savedIndex - cur2) < 6) {
                uint8_t *arr278 = *(uint8_t **)(self + 0x278);
                slot20 = *(uint32_t *)(arr278 + savedIndex * 4u);

                slot5c = 1;
                obj60 = *(uint8_t **)(self + 0x60);
                vt = *(uint32_t *)obj60;
                CALL_THIS(*(uint32_t *)vt, obj60, &slot5c);

                uint32_t idx1 = slot5c;
                vt = *(uint32_t *)mem10;
                CALL_THIS(*(uint32_t *)(vt + 8u), mem10, idx1, 0xffffffffu);

                arr38 = *(uint8_t **)(self + 0x38);
                *(uint32_t *)(arr38 + idx1 * 4u) = 0;

                arr70 = *(uint8_t **)(self + 0x70);
                uint8_t *obj1 = *(uint8_t **)(arr70 + idx1 * 8u + 4u);
                uint32_t vtObj = *(uint32_t *)obj1;
                CALL_THIS(*(uint32_t *)(vtObj + 0x38u), obj1, &slot10, &slot14);

                int32_t half10 = (int32_t)slot10 / 2;

                bufA[0] = 0;
                bufA[1] = 0;
                bufA[2] = (uint32_t)half10;
                bufA[3] = slot14;

                bufB[0] = (uint32_t)half10;
                bufB[1] = 0;
                bufB[2] = slot10;
                bufB[3] = slot14;

                uint32_t n = 1u + (*(uint32_t *)(self + 0xfe8) != 0);
                slot24 = n;
                slot5c = n;

                obj60 = *(uint8_t **)(self + 0x60);
                vt = *(uint32_t *)obj60;
                CALL_THIS(*(uint32_t *)vt, obj60, &slot5c);

                uint32_t idx2 = slot5c;
                vt = *(uint32_t *)mem10;
                CALL_THIS(*(uint32_t *)(vt + 8u), mem10, idx2, 0xffffffffu);

                arr38 = *(uint8_t **)(self + 0x38);
                *(uint32_t *)(arr38 + idx2 * 4u) = 0;

                arr70 = *(uint8_t **)(self + 0x70);
                uint8_t *obj2 = *(uint8_t **)(arr70 + idx2 * 8u + 4u);
                uint32_t vtArg2 = *(uint32_t *)arg;

                vt = *(uint32_t *)memf0;
                uint32_t cur3 = CALL_THIS(*(uint32_t *)(vt + 0x2cu), memf0);
                uint32_t diff3 = *(uint32_t *)(self + 0x268) - cur3;
                uint32_t dist3 = diff3 * 17u + 0x4bu;
                uint32_t coord1 = 0x39u - (uint32_t)half10;

                CALL_THIS(*(uint32_t *)(vtArg2 + 8u), arg, obj2, coord1, dist3, bufA, 0u, 0u);

                if ((int32_t)slot20 <= 0xe6) {
                    slot5c = slot24;

                    obj60 = *(uint8_t **)(self + 0x60);
                    vt = *(uint32_t *)obj60;
                    CALL_THIS(*(uint32_t *)vt, obj60, &slot5c);

                    uint32_t idx3 = slot5c;
                    vt = *(uint32_t *)mem10;
                    CALL_THIS(*(uint32_t *)(vt + 8u), mem10, idx3, 0xffffffffu);

                    arr38 = *(uint8_t **)(self + 0x38);
                    *(uint32_t *)(arr38 + idx3 * 4u) = 0;

                    arr70 = *(uint8_t **)(self + 0x70);
                    uint32_t vtArg3 = *(uint32_t *)arg;
                    uint8_t *obj3 = *(uint8_t **)(arr70 + idx3 * 8u + 4u);
                    slot24 = (uint32_t)obj3;

                    vt = *(uint32_t *)memf0;
                    uint32_t cur4 = CALL_THIS(*(uint32_t *)(vt + 0x2cu), memf0);
                    uint32_t diff4 = *(uint32_t *)(self + 0x268) - cur4;
                    uint32_t dist4 = diff4 * 17u + 0x4bu;
                    uint32_t coord2 = slot20 + 0x3du;

                    CALL_THIS(*(uint32_t *)(vtArg3 + 8u), arg, obj3, coord2, dist4, bufB, 0u, 0u);
                }
            }
        }
    }

    *(uint32_t *)(self + 0x2a8) = 0x3cu;
    *(uint32_t *)(self + 0x2ac) = 0xbfu;
    *(uint32_t *)(self + 0x2b0) = 0x199u;
    *(uint32_t *)(self + 0x2b4) = 0xcdu;

    CALL(TextInput_Draw, self + 0x2a8, arg);

    uint8_t *memDf4 = self + 0xdf4;
    vt = *(uint32_t *)memDf4;
    CALL_THIS(*(uint32_t *)(vt + 0xcu), memDf4, arg);

    uint8_t *memEbc = self + 0xebc;
    vt = *(uint32_t *)memEbc;
    return CALL_THIS(*(uint32_t *)(vt + 0xcu), memEbc, arg);
}
