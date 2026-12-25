#include "../decomp.h"

/* releases a refcounted string buffer, resets a virtual base, clears/frees a vector and calls two teardown helpers */
GAME_FN(0x456240, THISCALL, uint32_t, LayerLabel_Destruct, (uint8_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 0x98);
    if (p != 0) {
        uint8_t *hdr = (uint8_t *)(p - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0x18) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x18, 0x7fffffff);

    uint8_t *begin = (uint8_t *)FIELD(uint32_t, self, 0x78);
    uint8_t *end = (uint8_t *)FIELD(uint32_t, self, 0x7c);
    for (uint8_t *q = begin; q != end; q += 8) {
        CALL(OwnedPtr_Delete, q, 0);
    }
    FIELD(uint32_t, self, 0x7c) = (uint32_t)begin;
    for (uint8_t *q = (uint8_t *)FIELD(uint32_t, self, 0x78); q != begin; q += 8) {
        CALL(OwnedPtr_Delete, q, 0);
    }

    CALL(Mem_Free, FIELD(uint32_t, self, 0x78));
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x80) = 0;
    CALL(AssetList_Destruct, self + 0x18);
    return CALL(ScreenObject_Destruct, self);
}
