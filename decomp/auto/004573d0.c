#include "../decomp.h"

/* destructor: releases the shared picture text at +0xa8, empties the image vector at +0x88,
   resets the subobject at +0x28 and tears down the base objects */
GAME_FN(0x4573d0, THISCALL, uint32_t, CoinEffect_Destruct, (uint8_t *self)) {
    CALL(Surface_Destruct, self + 0xb4);

    uint32_t text = FIELD(uint32_t, self, 0xa8);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;

    FIELD(uint32_t, self, 0x28) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x28, 0x7fffffff);

    uint32_t begin = FIELD(uint32_t, self, 0x88);
    uint32_t end = FIELD(uint32_t, self, 0x8c);
    for (uint32_t entry = begin; entry != end; entry += 8) {
        CALL(OwnedPtr_Delete, (void *)entry, 0);
    }
    FIELD(uint32_t, self, 0x8c) = begin;

    end = FIELD(uint32_t, self, 0x88);
    for (uint32_t entry = end; entry != begin; entry += 8) {
        CALL(OwnedPtr_Delete, (void *)entry, 0);
    }

    uint32_t first = FIELD(uint32_t, self, 0x88);
    CALL(Mem_Free, first);
    FIELD(uint32_t, self, 0x88) = 0;
    FIELD(uint32_t, self, 0x8c) = 0;
    FIELD(uint32_t, self, 0x90) = 0;

    CALL(AssetList_Destruct, self + 0x28);
    return CALL(ScreenObject_Destruct, self);
}
