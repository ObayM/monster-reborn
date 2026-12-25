#include "../decomp.h"

/* destructor: release refcounted buffer, destroy embedded vector and sub-objects */
GAME_FN(0x484bb0, THISCALL, uint32_t, TutorialBustUp_Destruct, (uint8_t *self)) {
    uint8_t *sub = self + 0x28;
    uint32_t p = FIELD(uint32_t, self, 0xa8);
    if (p != 0) {
        uint8_t *q = (uint8_t *)(uintptr_t)(p - 1);
        uint8_t c = *q;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, q);
        } else {
            *q = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);

    uint8_t *begin = (uint8_t *)(uintptr_t)FIELD(uint32_t, sub, 0x60);
    uint8_t *end = (uint8_t *)(uintptr_t)FIELD(uint32_t, sub, 0x64);
    uint8_t *it;
    for (it = begin; it != end; it += 8) {
        CALL(OwnedPtr_Delete, it, 0);
    }
    FIELD(uint32_t, sub, 0x64) = (uint32_t)(uintptr_t)begin;
    uint8_t *it2 = (uint8_t *)(uintptr_t)FIELD(uint32_t, sub, 0x60);
    for (; it2 != begin; it2 += 8) {
        CALL(OwnedPtr_Delete, it2, 0);
    }
    uint8_t *storage = (uint8_t *)(uintptr_t)FIELD(uint32_t, sub, 0x60);
    CALL(Mem_Free, storage);
    FIELD(uint32_t, sub, 0x60) = 0;
    FIELD(uint32_t, sub, 0x64) = 0;
    FIELD(uint32_t, sub, 0x68) = 0;
    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
