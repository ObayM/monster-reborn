#include "../decomp.h"

/* Both sides' card views and the affect marks. */
GAME_FN(0x44cf70, THISCALL, uint32_t, CardViews_Destruct, (uint32_t this_ptr)) {
    uint8_t *self = (uint8_t *)this_ptr;

    CALL(Surface_Destruct, (uint32_t)(self + 0x964));

    uint32_t ref = *(uint32_t *)(self + 0x958);
    if (ref != 0) {
        uint8_t *p = (uint8_t *)(ref - 1);
        uint8_t c = *p;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)p);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }

    *(uint32_t *)(self + 0x958) = 0;
    *(uint32_t *)(self + 0x95c) = 0;
    *(uint32_t *)(self + 0x960) = 0;

    *(uint32_t *)(self + 0x8d8) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), (uint32_t)(self + 0x8d8), 0x7fffffff);

    uint32_t ebx = *(uint32_t *)(self + 0x938);
    uint32_t end = *(uint32_t *)(self + 0x93c);
    CALL_THIS(AT_OwnVec_DestroyRange, (uint32_t)(self + 0x934), ebx, end);
    *(uint32_t *)(self + 0x93c) = ebx;

    uint32_t ebp = *(uint32_t *)(self + 0x938);
    while (ebp != ebx) {
        CALL(OwnedPtr_Delete, ebp, 0);
        ebp += 8;
    }

    uint32_t begin = *(uint32_t *)(self + 0x938);
    CALL(Mem_Free, begin);
    *(uint32_t *)(self + 0x938) = 0;
    *(uint32_t *)(self + 0x93c) = 0;
    *(uint32_t *)(self + 0x940) = 0;

    CALL(AssetList_Destruct, (uint32_t)(self + 0x8d8));
    CALL(ScreenObject_Destruct, (uint32_t)(self + 0x8c0));

    return CALL(Array_DestructEach, (uint32_t)self, 0x460, 2, AT_SideViews_Destruct);
}
