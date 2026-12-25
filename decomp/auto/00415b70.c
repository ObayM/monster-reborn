#include "../decomp.h"

/* destructor: releases a refcounted string at 0x9c, destroys the 8-byte element vector at 0x7c, then runs the base destructors */
GAME_FN(0x415b70, THISCALL, uint32_t, BustUpResult_Destruct, (void *self)) {
    uint8_t *base = (uint8_t *)self;
    uint8_t *sub = base + 0x1c;
    uint32_t text = FIELD(uint32_t, base, 0x9c);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, sub, 0x80) = 0;
    FIELD(uint32_t, sub, 0x84) = 0;
    FIELD(uint32_t, sub, 0x88) = 0;
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), sub, 0x7fffffff);

    uint32_t last = FIELD(uint32_t, sub, 0x64);
    uint32_t first = FIELD(uint32_t, sub, 0x60);
    for (uint32_t slot = first; slot != last; slot += 8) {
        CALL(OwnVec_DestroyElement, slot);
    }
    FIELD(uint32_t, sub, 0x64) = first;
    for (uint32_t slot = FIELD(uint32_t, sub, 0x60); slot != first; slot += 8) CALL(OwnedPtr_Delete, slot, 0);
    CALL(Mem_Free, FIELD(uint32_t, sub, 0x60));
    FIELD(uint32_t, sub, 0x60) = 0;
    FIELD(uint32_t, sub, 0x64) = 0;
    FIELD(uint32_t, sub, 0x68) = 0;
    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
