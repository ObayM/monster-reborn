#include "../decomp.h"

/* tears down the object's sub-objects: calls cleanup helpers, restores base vtables and releases a refcounted buffer */
GAME_FN(0x43f980, THISCALL, uint32_t, YesNoDialog_Destruct, (uint8_t *self)) {
    uint32_t p;
    uint8_t c;
    uint8_t *hdr;

    CALL(DialogButton_Destruct, self + 0x120);
    CALL(DialogButton_Destruct, self + 0xe8);
    CALL(String_Tidy, self + 0xd8, 1);
    FIELD(uint32_t, self, 0x5c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x5c, 0x7fffffffu);
    CALL(OwnVec_DeleteAll, self + 0xb8);
    CALL(OwnVec_Clear, self + 0xb8);
    CALL(AssetList_Destruct, self + 0x5c);
    FIELD(uint32_t, self, 0x4c) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, self + 0x4c);
    FIELD(uint32_t, self, 0x4c) = ADDR(SharedRef_BaseVtable);
    FIELD(uint32_t, self, 0x48) = ADDR(TextLayoutRef_BaseVtable);

    p = FIELD(uint32_t, self, 0x38);
    if (p != 0) {
        hdr = (uint8_t *)(p - 1);
        c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
