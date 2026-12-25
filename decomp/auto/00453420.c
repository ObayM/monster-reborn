#include "../decomp.h"

/* tears down a game object: releases a refcounted pointer, clears an 8-byte-element vector, then destroys base subobjects */
GAME_FN(0x453420, THISCALL, uint32_t, ShuffleEffect_Destruct, (uint8_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 0x98);
    if (p != 0) {
        uint32_t q = p - 1;
        uint8_t ref = *(uint8_t *)q;
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, q);
        } else {
            *(uint8_t *)q = (uint8_t)(ref - 1);
        }
    }
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;

    uint8_t *sub = self + 0x18;
    FIELD(uint32_t, self, 0x18) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), sub, 0x7fffffff);

    uint32_t begin = FIELD(uint32_t, self, 0x78);
    uint32_t end = FIELD(uint32_t, self, 0x7c);
    for (uint32_t it = begin; it != end; it += 8) {
        CALL(OwnedPtr_Delete, it, 0);
    }
    FIELD(uint32_t, self, 0x7c) = begin;

    CALL(Mem_Free, begin);

    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x80) = 0;

    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
