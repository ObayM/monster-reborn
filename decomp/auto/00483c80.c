#include "../decomp.h"

/* Destructor-like cleanup: releases a refcounted object, resets vtable, destroys a vector and calls base teardown */
GAME_FN(0x483c80, THISCALL, uint32_t, DuelEndBanner_Destruct, (uint8_t *self)) {
    uint8_t *esi = self + 0x18;

    uint32_t p = FIELD(uint32_t, self, 0x98);
    if (p != 0) {
        uint8_t *c = (uint8_t *)(p - 1);
        uint8_t a = *c;
        if (a == 0 || a == 0xff) {
            CALL(Mem_Free, (uint32_t)c);
        } else {
            *c = (uint8_t)(a - 1);
        }
    }

    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0x18) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), esi, 0x7fffffff);

    uint32_t end = FIELD(uint32_t, self, 0x7c);
    uint32_t begin = FIELD(uint32_t, self, 0x78);
    uint32_t it = begin;
    for (; it != end; it += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)it, 0);
    }
    FIELD(uint32_t, self, 0x7c) = begin;

    uint32_t edi = FIELD(uint32_t, self, 0x78);
    uint32_t ebx = begin;
    for (; edi != ebx; edi += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)edi, 0);
    }

    uint32_t ptr = FIELD(uint32_t, self, 0x78);
    CALL(Mem_Free, ptr);
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x80) = 0;

    CALL(AssetList_Destruct, esi);
    return CALL(ScreenObject_Destruct, self);
}
