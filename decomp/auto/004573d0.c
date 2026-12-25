#include "../decomp.h"

/* destructor: releases refcounted buffer at +0xa8, tears down the subobject at +0x28
   (vtable reset, vector destroy, virtual/member calls) and calls the base destructor */
GAME_FN(0x4573d0, THISCALL, uint32_t, CoinEffect_Destruct, (uint8_t *self)) {
    uint32_t begin, end, e, p;

    CALL(Surface_Destruct, self + 0xb4);

    p = FIELD(uint32_t, self, 0xa8);
    if (p != 0) {
        uint8_t *rc = (uint8_t *)(p - 1);
        uint8_t c = *rc;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, rc);
        } else {
            *rc = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;

    FIELD(uint32_t, self, 0x28) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x28, 0x7fffffff);

    begin = FIELD(uint32_t, self, 0x88);
    end = FIELD(uint32_t, self, 0x8c);
    for (e = begin; e != end; e += 8) {
        CALL(OwnedPtr_Delete, (void *)e, 0);
    }
    FIELD(uint32_t, self, 0x8c) = begin;

    end = FIELD(uint32_t, self, 0x88);
    for (e = end; e != begin; e += 8) {
        CALL(OwnedPtr_Delete, (void *)e, 0);
    }

    p = FIELD(uint32_t, self, 0x88);
    CALL(Mem_Free, p);
    FIELD(uint32_t, self, 0x88) = 0;
    FIELD(uint32_t, self, 0x8c) = 0;
    FIELD(uint32_t, self, 0x90) = 0;

    CALL(AssetList_Destruct, self + 0x28);
    return CALL(ScreenObject_Destruct, self);
}
