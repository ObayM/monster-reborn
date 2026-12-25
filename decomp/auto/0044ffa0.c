#include "../decomp.h"

/* tears down the members of an object: releases the string at +0xfc, destroys the 8-byte-element array at +0xdc,
   resets the sub-object at +0x7c, then destroys the sub-object at +0x24 and the base at +0x00 */
GAME_FN(0x44ffa0, THISCALL, uint32_t, SpSummonEffect_Destruct, (uint8_t *self)) {
    uint32_t p, begin, end;

    CALL(Surface_Destruct, self + 0x108);

    p = FIELD(uint32_t, self, 0xfc);
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint8_t *)(p - 1));
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xfc) = 0;
    FIELD(uint32_t, self, 0x100) = 0;
    FIELD(uint32_t, self, 0x104) = 0;

    FIELD(uint32_t, self, 0x7c) = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x7c, 0x7fffffff);

    /* the original's first loop (call OwnedPtr_MoveAssign) is unreachable: cmp edi,edi always sets ZF */
    begin = FIELD(uint32_t, self, 0xdc);
    end = FIELD(uint32_t, self, 0xe0);
    for (p = begin; p != end; p += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)p, 0);
    }
    FIELD(uint32_t, self, 0xe0) = begin;
    for (p = FIELD(uint32_t, self, 0xdc); p != begin; p += 8) CALL(OwnedPtr_Delete, (uint8_t *)p, 0);
    CALL(Mem_Free, FIELD(uint32_t, self, 0xdc));
    FIELD(uint32_t, self, 0xdc) = 0;
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;

    CALL(AssetList_Destruct, self + 0x7c);
    CALL(CardArt_Destruct, self + 0x24);
    return CALL(ScreenObject_Destruct, self);
}
