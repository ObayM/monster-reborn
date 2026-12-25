#include "../decomp.h"

/* releases the refcounted string at this+0x9c and tears down the sub-object at this+0x1c */
GAME_FN(0x4489e0, THISCALL, uint32_t, Match_DestructBanner, (uint32_t *self)) {
    uint32_t *sub = (uint32_t *)((uint8_t *)self + 0x1c); /* esi */
    uint32_t text = FIELD(uint32_t, self, 0x9c);

    if (text != 0) {
        uint8_t uses = *(uint8_t *)(text - 1);
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0x1c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), sub, 0x7fffffff);

    {
        uint32_t begin = FIELD(uint32_t, self, 0x7c);
        uint32_t end = FIELD(uint32_t, self, 0x80);
        uint32_t it;

        for (it = begin; it != end; it += 8)
            CALL(OwnedPtr_Delete, (uint8_t *)it, 0);
        FIELD(uint32_t, self, 0x80) = begin;

        it = FIELD(uint32_t, self, 0x7c);
        while (it != begin) {
            CALL(OwnedPtr_Delete, (uint8_t *)it, 0);
            it += 8;
        }

        CALL(Mem_Free, FIELD(uint32_t, self, 0x7c));
        FIELD(uint32_t, self, 0x7c) = 0;
        FIELD(uint32_t, self, 0x80) = 0;
        FIELD(uint32_t, self, 0x84) = 0;
    }

    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
