#include "../decomp.h"

/* Destructor: releases the text layout reference, the buttons, both picture sets and the control base */
GAME_FN(0x474a90, THISCALL, uint32_t, WarningWindow_Destruct, (uint8_t *self)) {
    CALL(Surface_Destruct, self + 0x2c8);

    /* the text layout reference: unlink it, or drop the object it still owns when it is empty */
    FIELD(uint32_t, self, 0x2b8) = ADDR(SharedRef_TextLayoutVtable);
    uint32_t next = FIELD(uint32_t, self, 0x2c0);
    if (next != 0) {
        if (next == (uint32_t)(self + 0x2b8)) {
            uint32_t obj = FIELD(uint32_t, self, 0x2bc);
            if (obj != 0) {
                uint32_t vtable = FIELD(uint32_t, (void *)(uint32_t)obj, 0);
                uint32_t dtor = FIELD(uint32_t, (void *)(uint32_t)vtable, 0);
                CALL_THIS(dtor, (void *)(uint32_t)obj, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, self, 0x2c4);
            FIELD(uint32_t, (void *)(uint32_t)next, 0xc) = prev;
            prev = FIELD(uint32_t, self, 0x2c4);
            next = FIELD(uint32_t, self, 0x2c0);
            FIELD(uint32_t, (void *)(uint32_t)prev, 0x8) = next;
        }
        FIELD(uint32_t, self, 0x2c4) = 0;
        FIELD(uint32_t, self, 0x2c0) = 0;
    }
    FIELD(uint32_t, self, 0x2bc) = 0;
    FIELD(uint32_t, self, 0x2b8) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0x2b4) = ADDR(TextLayoutRef_BaseVtable);

    CALL(Array_DestructEach, (uint32_t)(self + 0x1e8), 0xc8, 1, AT_Button_Destruct);

    CALL(String_Tidy, self + 0x1d0, 1);
    FIELD(uint32_t, self, 0x154) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x154, 0x7fffffff);

    CALL(OwnVec_DeleteAll, self + 0x1b0);
    CALL(OwnVec_Clear, self + 0x1b0);
    CALL(AssetList_Destruct, self + 0x154);

    FIELD(uint32_t, self, 0xf0) = ADDR(Control_Vtable);
    FIELD(uint32_t, self, 0xf4) = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, self + 0xf4);
    FIELD(uint32_t, self, 0xf4) = ADDR(BaseRef_Vtable);

    uint32_t last = FIELD(uint32_t, self, 0xe4);
    uint32_t entry = FIELD(uint32_t, self, 0xe0);
    while (entry != last) {
        uint32_t vtable = FIELD(uint32_t, (void *)(uint32_t)entry, 0);
        uint32_t dtor = FIELD(uint32_t, (void *)(uint32_t)vtable, 0);
        CALL_THIS(dtor, (void *)(uint32_t)entry, 0);
        entry += 0x10;
    }

    uint32_t first = FIELD(uint32_t, self, 0xe0);
    CALL(Mem_Free, first);
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;

    CALL(String_Tidy, self + 0x8c, 1);
    FIELD(uint32_t, self, 0x10) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x10, 0x7fffffff);

    CALL(OwnVec_DeleteAll, self + 0x6c);
    CALL(OwnVec_Clear, self + 0x6c);
    CALL(AssetList_Destruct, self + 0x10);

    return CALL(ScreenObject_Destruct, self);
}
