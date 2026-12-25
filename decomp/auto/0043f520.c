#include "../decomp.h"

/* constructor: initializes the sub-objects/vtables and a refcounted string member at fixed offsets of `this` */
GAME_FN(0x43f520, THISCALL, uint32_t, OkDialog_Destruct, (uint8_t *self)) {
    uint32_t p;
    uint8_t *base;
    uint8_t rc;

    CALL(DialogButton_Destruct, self + 0xe8);
    CALL(String_Tidy, self + 0xd8, 1);
    FIELD(uint32_t, self, 0x5c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x5c, 0x7fffffff);
    CALL(OwnVec_DeleteAll, self + 0xb8);
    CALL(OwnVec_Clear, self + 0xb8);
    CALL(AssetList_Destruct, self + 0x5c);
    FIELD(uint32_t, self, 0x4c) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, self + 0x4c);
    FIELD(uint32_t, self, 0x4c) = ADDR(SharedRef_BaseVtable);
    FIELD(uint32_t, self, 0x48) = ADDR(TextLayoutRef_BaseVtable);
    p = FIELD(uint32_t, self, 0x38);
    if (p != 0) {
        base = (uint8_t *)(p - 1);
        rc = *base;
        if (rc == 0 || rc == 0xff) {
            CALL(Mem_Free, base);
        } else {
            *base = (uint8_t)(rc - 1);
        }
    }
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
