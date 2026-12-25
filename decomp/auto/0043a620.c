#include "../decomp.h"

/* constructor that installs multiple vtables and initializes embedded subobjects */
GAME_FN(0x43a620, THISCALL, uint32_t, DuelList_Destruct, (uint8_t *self)) {
    uint32_t old;

    FIELD(uint32_t, self, 0x00) = ADDR(DuelList_Vtable);

    CALL(String_Tidy, self + 0x2a0, 1u);
    CALL(ImageList_Destruct, self + 0x224);

    FIELD(uint32_t, self, 0x1c0) = ADDR(Control_Vtable);
    FIELD(uint32_t, self, 0x1c4) = ADDR(SharedRef_MouseVtable);
    CALL(SharedRef_Unlink, self + 0x1c4);
    FIELD(uint32_t, self, 0x1c4) = ADDR(SharedRef_BaseVtable);

    old = FIELD(uint32_t, self, 0x1ac);
    CALL(Mem_Free, old);
    FIELD(uint32_t, self, 0x1ac) = 0;
    FIELD(uint32_t, self, 0x1b0) = 0;
    FIELD(uint32_t, self, 0x1b4) = 0;

    CALL(Array_DestructEach, (uint32_t)(self + 0x158), 0x10u, 5u, AT_SharedRef_DestructCardView);

    CALL(String_Tidy, self + 0x148, 1u);
    FIELD(uint32_t, self, 0xcc) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0xcc, 0x7fffffffu);
    CALL(OwnVec_DeleteAll, self + 0x128);
    CALL(OwnVec_Clear, self + 0x128);
    CALL(AssetList_Destruct, self + 0xcc);

    CALL(String_Tidy, self + 0xbc, 1u);
    FIELD(uint32_t, self, 0x40) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x40, 0x7fffffffu);
    CALL(OwnVec_DeleteAll, self + 0x9c);
    CALL(OwnVec_Clear, self + 0x9c);
    CALL(AssetList_Destruct, self + 0x40);

    FIELD(uint32_t, self, 0x00) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
