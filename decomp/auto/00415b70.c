#include "../decomp.h"

/* destructor: releases a refcounted string at 0x9c, destroys the 8-byte element vector at 0x7c, then runs the base destructors */
GAME_FN(0x415b70, THISCALL, uint32_t, BustUpResult_Destruct, (void *self)) {
    uint8_t *base = (uint8_t *)self;
    uint8_t *sub = base + 0x1c;
    uint32_t str = FIELD(uint32_t, base, 0x9c);
    if (str != 0) {
        uint8_t *hdr = (uint8_t *)(str - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, sub, 0x80) = 0;
    FIELD(uint32_t, sub, 0x84) = 0;
    FIELD(uint32_t, sub, 0x88) = 0;
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);

    uint32_t last = FIELD(uint32_t, sub, 0x64);
    uint32_t first = FIELD(uint32_t, sub, 0x60);
    for (uint32_t p = first; p != last; p += 8) {
        CALL(OwnVec_DestroyElement, p);
    }
    FIELD(uint32_t, sub, 0x64) = first;
    for (uint32_t p = FIELD(uint32_t, sub, 0x60); p != first; p += 8) CALL(OwnedPtr_Delete, p, 0);
    CALL(Mem_Free, FIELD(uint32_t, sub, 0x60));
    FIELD(uint32_t, sub, 0x60) = 0;
    FIELD(uint32_t, sub, 0x64) = 0;
    FIELD(uint32_t, sub, 0x68) = 0;
    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
