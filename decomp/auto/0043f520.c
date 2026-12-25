#include "../decomp.h"

/* destructor: tears down the ok button, the pictures and the text, then the popup base */
GAME_FN(0x43f520, THISCALL, uint32_t, OkDialog_Destruct, (uint8_t *self)) {
    uint32_t text;
    uint8_t *users;
    uint8_t uses;

    CALL(DialogButton_Destruct, self + 0xe8);
    CALL(String_Tidy, self + 0xd8, 1);
    FIELD(uint32_t, self, 0x5c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x5c, 0x7fffffff);
    CALL(OwnVec_DeleteAll, self + 0xb8);
    CALL(OwnVec_Clear, self + 0xb8);
    CALL(AssetList_Destruct, self + 0x5c);
    FIELD(uint32_t, self, 0x4c) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, self + 0x4c);
    FIELD(uint32_t, self, 0x4c) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0x48) = ADDR(TextLayoutRef_BaseVtable);
    text = FIELD(uint32_t, self, 0x38);
    if (text != 0) {
        users = (uint8_t *)(text - 1);
        uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
