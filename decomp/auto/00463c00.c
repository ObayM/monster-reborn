#include "../decomp.h"

/* cleanup/destructor: releases a refcounted object, resets the base at +0x18, frees the array at +0x78, then runs two sub-cleanups */
GAME_FN(0x463c00, THISCALL, uint32_t, SelectBox_Destruct, (uint8_t *self)) {
    CALL(Surface_Destruct, self + 0xa4);

    uint32_t obj = *(uint32_t *)(self + 0x98);
    if (obj != 0) {
        uint8_t *ref = (uint8_t *)(obj - 1);
        uint8_t c = *ref;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            *ref = (uint8_t)(c - 1);
        }
    }
    *(uint32_t *)(self + 0x98) = 0;
    *(uint32_t *)(self + 0x9c) = 0;
    *(uint32_t *)(self + 0xa0) = 0;

    *(uint32_t *)(self + 0x18) = ADDR(ImageList_Vtable);
    uint32_t fn = GAME_VAR(uint32_t, 0x5da4c4);
    CALL_THIS(fn, self + 0x18, 0x7fffffff);

    uint32_t begin = *(uint32_t *)(self + 0x78);
    uint32_t end = *(uint32_t *)(self + 0x7c);
    CALL(OwnVec_DestroyRange, begin, end);
    *(uint32_t *)(self + 0x7c) = begin;

    uint32_t arr = *(uint32_t *)(self + 0x78);
    CALL(Mem_Free, arr);
    *(uint32_t *)(self + 0x78) = 0;
    *(uint32_t *)(self + 0x7c) = 0;
    *(uint32_t *)(self + 0x80) = 0;

    CALL(AssetList_Destruct, self + 0x18);
    return CALL(ScreenObject_Destruct, self + 0x4);
}
