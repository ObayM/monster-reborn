#include "../decomp.h"

/* Tears down the object's owned subobjects, lists, and virtual state. */
GAME_FN(0x450e80, THISCALL, uint32_t, BreakEffect_Destruct, (uint8_t *self)) {
    uint32_t begin;
    uint32_t finish;
    uint32_t cur;
    uint32_t ref;
    uint8_t *refp;
    uint8_t refcount;
    uint32_t block;

    CALL(CardArt_Destruct, self + 0xac);

    ref = FIELD(uint32_t, self, 0xa0);
    if (ref != 0) {
        refp = (uint8_t *)(ref - 1);
        refcount = *refp;
        if (refcount == 0 || refcount == 0xff) {
            CALL(Mem_Free, refp);
        } else {
            *refp = (uint8_t)(refcount - 1);
        }
    }

    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;

    FIELD(uint32_t, self, 0x20) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x20, 0x7fffffff);

    begin = FIELD(uint32_t, self, 0x80);
    finish = FIELD(uint32_t, self, 0x84);

    cur = begin;
    while (cur != finish) {
        CALL(OwnedPtr_Delete, (uint8_t *)cur, 0);
        cur += 8;
    }

    FIELD(uint32_t, self, 0x84) = begin;

    cur = FIELD(uint32_t, self, 0x80);
    while (cur != begin) {
        CALL(OwnedPtr_Delete, (uint8_t *)cur, 0);
        cur += 8;
    }

    block = FIELD(uint32_t, self, 0x80);
    CALL(Mem_Free, (uint8_t *)block);

    FIELD(uint32_t, self, 0x80) = 0;
    FIELD(uint32_t, self, 0x84) = 0;
    FIELD(uint32_t, self, 0x88) = 0;

    CALL(AssetList_Destruct, self + 0x20);
    return CALL(ScreenObject_Destruct, self);
}
