#include "../decomp.h"

/* destructor: releases the layout's name string and picture vector, then runs the base cleanup */
GAME_FN(0x4151b0, THISCALL, uint32_t, BustUpStart_Destruct, (uint32_t self)) {
    uint32_t list = self + 0x18;
    uint32_t text = FIELD(uint32_t, self, 0x98);
    if (text != 0) {
        uint8_t users = FIELD(uint8_t, text - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, text - 1, 0) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, list, 0x80) = 0;
    FIELD(uint32_t, list, 0x84) = 0;
    FIELD(uint32_t, list, 0x88) = 0;
    FIELD(uint32_t, list, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    uint32_t first = FIELD(uint32_t, list, 0x60);
    uint32_t last = FIELD(uint32_t, list, 0x64);
    uint32_t entry;
    for (entry = first; entry != last; entry += 8) {
        CALL(OwnVec_DestroyElement, entry);
    }
    FIELD(uint32_t, list, 0x64) = first;
    entry = FIELD(uint32_t, list, 0x60);
    while (entry != first) {
        CALL(OwnedPtr_Delete, entry, 0);
        entry += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, list, 0x60));
    FIELD(uint32_t, list, 0x60) = 0;
    FIELD(uint32_t, list, 0x64) = 0;
    FIELD(uint32_t, list, 0x68) = 0;
    CALL(AssetList_Destruct, list);
    return CALL(ScreenObject_Destruct, self);
}
