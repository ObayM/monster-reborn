#include "../decomp.h"

/* Destroys an object: releases its embedded arrays, vectors, shared reference and string, then calls the base destructor. */
GAME_FN(0x4406a0, THISCALL, uint32_t, PositionDialog_Destruct, (uint8_t *self)) {
    uint8_t *cards = self + 0xb8;

    CALL(Array_DestructEach, self + 0xe8, 0xb8, 2, AT_CardView_Destruct);

    CALL(String_Tidy, self + 0xd8, 1);

    FIELD(uint32_t, self, 0x5c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x5c, 0x7fffffff);

    CALL(OwnVec_DeleteAll, cards);
    CALL(OwnVec_Clear, cards);
    CALL(AssetList_Destruct, self + 0x5c);

    FIELD(uint32_t, self, 0x4c) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, self + 0x4c);
    FIELD(uint32_t, self, 0x4c) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0x48) = ADDR(TextLayoutRef_BaseVtable);

    {
        uint32_t text = FIELD(uint32_t, self, 0x38);
        if (text != 0) {
            uint8_t *users = (uint8_t *)(text - 1);
            uint8_t user_count = *users;
            if (user_count == 0 || user_count == 0xff) {
                CALL(Mem_Free, users);
            } else {
                *users = (uint8_t)(user_count - 1);
            }
        }
    }

    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;

    FIELD(uint32_t, self, 0x00) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
