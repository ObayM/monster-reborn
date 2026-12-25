#include "../decomp.h"

/* releases an embedded object's sub-resources and destroys its internal containers */
GAME_FN(0x44d3e0, THISCALL, uint32_t, HelpWindow_Destruct, (uint8_t *self)) {
    uint8_t *base = self;
    uint8_t *sub = base + 0x1c;
    uint32_t p;
    uint8_t *q;
    uint8_t v;
    uint8_t *begin;
    uint8_t *end;
    uint8_t *it;

    p = FIELD(uint32_t, base, 0x9c);
    if (p != 0) {
        q = (uint8_t *)(uintptr_t)(p - 1);
        v = *q;
        if (v == 0 || v == 0xff) {
            CALL(Mem_Free, q);
        } else {
            *q = (uint8_t)(v - 1);
        }
    }
    FIELD(uint32_t, base, 0x9c) = 0;
    FIELD(uint32_t, base, 0xa0) = 0;
    FIELD(uint32_t, base, 0xa4) = 0;

    FIELD(uint32_t, sub, 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), sub, 0x7fffffff);

    begin = (uint8_t *)(uintptr_t)FIELD(uint32_t, sub, 0x60);
    end = (uint8_t *)(uintptr_t)FIELD(uint32_t, sub, 0x64);
    for (it = begin; it != end; it += 8) {
        CALL(OwnedPtr_Delete, it, 0);
    }
    FIELD(uint32_t, sub, 0x64) = (uint32_t)(uintptr_t)begin;

    CALL(Mem_Free, begin);
    FIELD(uint32_t, sub, 0x60) = 0;
    FIELD(uint32_t, sub, 0x64) = 0;
    FIELD(uint32_t, sub, 0x68) = 0;

    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, base);
}
