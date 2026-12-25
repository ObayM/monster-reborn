#include "../decomp.h"

/* releases a refcounted block, then tears down an embedded object and its vector of 8-byte elements */
GAME_FN(0x450460, THISCALL, uint32_t, ActivateEffect_Destruct, (uint8_t *self)) {
    uint32_t buf, begin, end, p, q;
    uint8_t *sub;

    CALL(Surface_Destruct, (uint32_t *)(self + 0xac));

    buf = FIELD(uint32_t, self, 0xa0);
    if (buf != 0) {
        uint8_t *prefix = (uint8_t *)(buf - 1);
        uint8_t refs = *prefix;
        if (refs == 0 || refs == 0xff) {
            CALL(Mem_Free, prefix);
        } else {
            *prefix = (uint8_t)(refs - 1);
        }
    }
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;

    sub = self + 0x20;
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    {
        uint32_t fn = GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14);
        CALL_THIS(fn, sub, 0x7fffffff);
    }

    begin = FIELD(uint32_t, sub, 0x60);
    end = FIELD(uint32_t, sub, 0x64);
    for (p = begin; p != end; p += 8)
        CALL(OwnedPtr_Delete, (uint8_t *)p, 0);

    FIELD(uint32_t, sub, 0x64) = begin;

    q = FIELD(uint32_t, sub, 0x60);
    for (p = q; p != begin; p += 8)
        CALL(OwnedPtr_Delete, (uint8_t *)p, 0);

    buf = FIELD(uint32_t, sub, 0x60);
    CALL(Mem_Free, buf);
    FIELD(uint32_t, sub, 0x60) = 0;
    FIELD(uint32_t, sub, 0x64) = 0;
    FIELD(uint32_t, sub, 0x68) = 0;

    CALL(AssetList_Destruct, sub);

    return CALL(ScreenObject_Destruct, self);
}
