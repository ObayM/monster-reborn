#include "../decomp.h"

/* destructor: frees the pictures, strings and references of the balloon, bust-up and back layout */
GAME_FN(0x48d4c0, THISCALL, uint32_t, Tutorial_Destruct, (uint8_t *self)) {
    uint32_t text;
    uint8_t users;

    CALL(ScreenObject_Destruct, (uint32_t *)(self + 0x224));

    FIELD(uint32_t, self, 0x208) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, (void *)(self + 0x208));
    FIELD(uint32_t, self, 0x208) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0x204) = ADDR(TextLayoutRef_BaseVtable);

    CALL(String_Tidy, (uint8_t *)(self + 0x1f4), 1u);

    FIELD(uint32_t, self, 0x178) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), (uint8_t *)(self + 0x178), 0x7fffffffu);

    CALL(OwnVec_DeleteAll, (uint8_t *)(self + 0x1d4));
    CALL(OwnVec_Clear, (uint8_t *)(self + 0x1d4));
    CALL(AssetList_Destruct, (uint8_t *)(self + 0x178));
    CALL(ScreenObject_Destruct, (uint32_t *)(self + 0x160));

    CALL(String_Tidy, (uint8_t *)(self + 0x150), 1u);

    FIELD(uint32_t, self, 0xd4) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), (uint8_t *)(self + 0xd4), 0x7fffffffu);

    {
        uint32_t first = FIELD(uint32_t, self, 0x134);
        uint32_t last = FIELD(uint32_t, self, 0x138);
        CALL(OwnVec_Erase, (uint8_t *)(self + 0x130), first, last);
    }
    CALL(OwnVec_Clear, (uint8_t *)(self + 0x130));
    CALL(AssetList_Destruct, (uint8_t *)(self + 0xd4));
    CALL(ScreenObject_Destruct, (uint32_t *)(self + 0xac));

    text = FIELD(uint32_t, self, 0xa0);
    if (text != 0) {
        users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;

    FIELD(uint32_t, self, 0x20) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), (uint8_t *)(self + 0x20), 0x7fffffffu);
    CALL(OwnVec_DeleteAll, (uint8_t *)(self + 0x7c));
    CALL(OwnVec_Clear, (uint8_t *)(self + 0x7c));
    CALL(AssetList_Destruct, (uint8_t *)(self + 0x20));
    return CALL(ScreenObject_Destruct, (uint32_t *)self);
}
