#include "../decomp.h"

/* resets a subobject, releasing a reference, clearing a vector and calling cleanup methods */
GAME_FN(0x415460, THISCALL, uint32_t, BustUpStart_DestructBase, (uint8_t *self)) {
    uint8_t *sub = self + 0x18;
    uint32_t ref = *(uint32_t *)(self + 0x98);

    if (ref != 0) {
        uint8_t *p = (uint8_t *)(ref - 1);
        uint8_t c = *p;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }

    *(uint32_t *)(self + 0x98) = 0;
    *(uint32_t *)(self + 0x9c) = 0;
    *(uint32_t *)(self + 0xa0) = 0;
    *(uint32_t *)(self + 0x18) = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);

    uint32_t begin = *(uint32_t *)(sub + 0x60);
    uint32_t end = *(uint32_t *)(sub + 0x64);

    for (uint32_t p = begin; p != end; p += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)p, 0);
    }

    *(uint32_t *)(sub + 0x64) = begin;

    uint32_t begin2 = *(uint32_t *)(sub + 0x60);
    for (uint32_t p = begin2; p != begin; p += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)p, 0);
    }

    uint32_t to_free = *(uint32_t *)(sub + 0x60);
    CALL(Mem_Free, to_free);

    *(uint32_t *)(sub + 0x60) = 0;
    *(uint32_t *)(sub + 0x64) = 0;
    *(uint32_t *)(sub + 0x68) = 0;

    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
