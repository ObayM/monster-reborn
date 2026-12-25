#include "../decomp.h"

/* constructs and initializes the game's large global object graph */
GAME_FN(0x46c5f0, THISCALL, uint32_t, TrunkPanel_Destruct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x0000) = ADDR(TrunkPanel_Vtable);

    GAME_VAR(uint32_t, ADDR(TrunkPanel_SlideX)) = 0u;
    TrunkPanel_ScrollPending = 0u;
    TrunkPanel_ListStale = 0u;

    CALL(Array_DestructEach, self + 0x4558, 0xd8u, 0x0au, AT_Label_Destruct);
    CALL(Array_DestructEach, self + 0x3ce8, 0xd8u, 0x0au, AT_Label_Destruct);

    FIELD(uint32_t, self, 0x3c0c) = ADDR(Label_Vtable);
    {
        uint32_t count = Label_Users - 1u;
        Label_Users = count;
        if (count == 0u) {
            uint32_t obj = Label_Pictures;
            if (obj != 0u) {
                uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x00);
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x34), (void *)(uintptr_t)obj, 1u);
                Label_Pictures = 0u;
            }
        }
    }
    CALL(Surface_Destruct, self + 0x3c1c);
    CALL(ScreenObject_Destruct, self + 0x3c0c);

    FIELD(uint32_t, self, 0x3b34) = ADDR(Label_Vtable);
    {
        uint32_t count = Label_Users - 1u;
        Label_Users = count;
        if (count == 0u) {
            uint32_t obj = Label_Pictures;
            if (obj != 0u) {
                uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x00);
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x34), (void *)(uintptr_t)obj, 1u);
                Label_Pictures = 0u;
            }
        }
    }
    CALL(Surface_Destruct, self + 0x3b44);
    CALL(ScreenObject_Destruct, self + 0x3b34);

    CALL(Array_DestructEach, self + 0x32c4, 0xd8u, 0xau, AT_Label_Destruct);
    CALL(Array_DestructEach, self + 0x2a54, 0xd8u, 0xau, AT_Label_Destruct);
    CALL(Array_DestructEach, self + 0x21e4, 0xd8u, 0xau, AT_Label_Destruct);
    CALL(Array_DestructEach, self + 0x1974, 0xd8u, 0xau, AT_Label_Destruct);
    CALL(Array_DestructEach, self + 0x1104, 0xd8u, 0xau, AT_Label_Destruct);
    CALL(Array_DestructEach, self + 0x086c, 0xdcu, 0xau, AT_TextSprite_Destruct);
    CALL(Array_DestructEach, self + 0x022c, 0xc8u, 0x8u, AT_Button_Destruct);

    CALL(Surface_Destruct, self + 0x01a8);

    {
        uint32_t p = FIELD(uint32_t, self, 0x019c);
        if (p != 0u) {
            uint8_t *meta = (uint8_t *)(uintptr_t)(p - 1u);
            uint8_t c = *meta;
            if (c == 0u || c == 0xffu) {
                CALL(Mem_Free, meta);
            } else {
                *meta = (uint8_t)(c - 1u);
            }
        }
    }
    FIELD(uint32_t, self, 0x019c) = 0u;
    FIELD(uint32_t, self, 0x01a0) = 0u;
    FIELD(uint32_t, self, 0x01a4) = 0u;

    FIELD(uint32_t, self, 0x011c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x011c, 0x7fffffffu);
    CALL(OwnVec_DeleteAll, self + 0x0178);
    CALL(OwnVec_Clear, self + 0x0178);
    CALL(AssetList_Destruct, self + 0x011c);

    CALL(String_Tidy, self + 0x00f0, 1u);

    FIELD(uint32_t, self, 0x0074) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x0074, 0x7fffffffu);
    CALL(OwnVec_DeleteAll, self + 0x00d0);
    CALL(OwnVec_Clear, self + 0x00d0);
    CALL(AssetList_Destruct, self + 0x0074);

    FIELD(uint32_t, self, 0x0010) = ADDR(Control_Vtable);
    FIELD(uint32_t, self, 0x0014) = ADDR(MouseRef_Vtable);

    {
        uint32_t next = FIELD(uint32_t, self, 0x001c);
        if (next != 0u) {
            if (next == (uint32_t)(uintptr_t)(self + 0x0014)) {
                uint32_t obj = FIELD(uint32_t, self, 0x0018);
                if (obj != 0u) {
                    uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x00);
                    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x24), (void *)(uintptr_t)obj, 1u);
                }
            } else {
                uint32_t prev = FIELD(uint32_t, self, 0x0020);
                FIELD(uint32_t, (void *)(uintptr_t)next, 0x0c) = prev;
                uint32_t prev2 = FIELD(uint32_t, self, 0x0020);
                uint32_t next2 = FIELD(uint32_t, self, 0x001c);
                FIELD(uint32_t, (void *)(uintptr_t)prev2, 0x08) = next2;
            }
            FIELD(uint32_t, self, 0x0020) = 0u;
            FIELD(uint32_t, self, 0x001c) = 0u;
        }
    }

    FIELD(uint32_t, self, 0x0018) = 0u;
    FIELD(uint32_t, self, 0x0014) = ADDR(BaseRef_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
