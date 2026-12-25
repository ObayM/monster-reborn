#include "../decomp.h"

static void ReleaseRef_44d0d0(uint32_t p)
{
    uint8_t *base;
    uint8_t c;

    if (p == 0) {
        return;
    }
    base = (uint8_t *)(p - 1);
    c = *base;
    if (c == 0 || c == 0xff) {
        CALL(Mem_Free, base);
    } else {
        *base = (uint8_t)(c - 1);
    }
}

/* clears and reinitializes the two embedded subobjects */
GAME_FN(0x44d0d0, THISCALL, uint32_t, LifePanel_Destruct, (uint8_t *self)) {
    ReleaseRef_44d0d0(*(uint32_t *)(self + 0x18c));
    *(uint32_t *)(self + 0x18c) = 0;
    *(uint32_t *)(self + 0x190) = 0;
    *(uint32_t *)(self + 0x194) = 0;

    *(uint32_t *)(self + 0x10c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x10c, 0x7fffffff);

    CALL(OwnVec_Erase, self + 0x168,
              *(uint32_t *)(self + 0x16c),
              *(uint32_t *)(self + 0x170));
    CALL(OwnVec_Clear, self + 0x168);
    CALL(AssetList_Destruct, self + 0x10c);

    ReleaseRef_44d0d0(*(uint32_t *)(self + 0x100));
    *(uint32_t *)(self + 0x100) = 0;
    *(uint32_t *)(self + 0x104) = 0;
    *(uint32_t *)(self + 0x108) = 0;

    *(uint32_t *)(self + 0x80) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x80, 0x7fffffff);

    CALL(OwnVec_Erase, self + 0xdc,
              *(uint32_t *)(self + 0xe0),
              *(uint32_t *)(self + 0xe4));
    CALL(OwnVec_DestroyRange,
             *(uint32_t *)(self + 0xe0),
             *(uint32_t *)(self + 0xe4));
    CALL(Mem_Free, *(uint32_t *)(self + 0xe0));
    *(uint32_t *)(self + 0xe0) = 0;
    *(uint32_t *)(self + 0xe4) = 0;
    *(uint32_t *)(self + 0xe8) = 0;

    CALL(AssetList_Destruct, self + 0x80);
    return CALL(Array_DestructEach, (uint32_t)self, 0x40, 2, AT_LifeDisplay_Destruct);
}
