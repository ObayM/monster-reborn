#include "../decomp.h"

/* destructor-like teardown: releases the refcounted buffer at 0x98, resets the 0x18 sub-object and frees its element array at 0x78 */
GAME_FN(0x40dee0, THISCALL, uint32_t, AffectMarks_Destruct, (uint8_t *self)) {
    uint8_t *sub = self + 0x18;
    uint32_t ebp, edi, ebx;
    uint32_t p;

    CALL(Surface_Destruct, self + 0xa4);

    p = FIELD(uint32_t, self, 0x98);
    if (p != 0) {
        uint8_t *rc = (uint8_t *)(p - 1);
        uint8_t c = *rc;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, rc);
        } else {
            *rc = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, sub, 0x80) = 0;
    FIELD(uint32_t, sub, 0x84) = 0;
    FIELD(uint32_t, sub, 0x88) = 0;
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);

    /* first loop (edi == ebx compare) never runs */
    ebp = FIELD(uint32_t, sub, 0x60);

    ebx = FIELD(uint32_t, sub, 0x64);
    edi = ebp;
    while (edi != ebx) {
        CALL(OwnedPtr_Delete, edi, 0);
        edi += 8;
    }
    FIELD(uint32_t, sub, 0x64) = ebp;

    edi = FIELD(uint32_t, sub, 0x60);
    ebx = ebp;
    while (edi != ebx) {
        CALL(OwnedPtr_Delete, edi, 0);
        edi += 8;
    }

    CALL(Mem_Free, FIELD(uint32_t, sub, 0x60));
    FIELD(uint32_t, sub, 0x60) = 0;
    FIELD(uint32_t, sub, 0x64) = 0;
    FIELD(uint32_t, sub, 0x68) = 0;

    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
