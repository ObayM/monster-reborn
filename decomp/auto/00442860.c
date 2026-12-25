#include "../decomp.h"

/* tears down embedded subobjects, releases shared references, and resets vtables */
GAME_FN(0x442860, THISCALL, uint32_t, AttributeDialog_Destruct, (uint8_t *self)) {
    uint32_t next;
    uint32_t obj;
    uint32_t vtable;
    uint32_t fn;
    uint32_t prev;
    uint32_t prev2;
    uint32_t next2;
    uint8_t *icons;
    uint8_t *ref;
    uint8_t users;

    FIELD(uint32_t, self, 0x178) = ADDR(SharedRef_TextLayoutVtable);
    next = FIELD(uint32_t, self, 0x180);
    if (next != 0) {
        if (next == (uint32_t)(uintptr_t)(self + 0x178)) {
            obj = FIELD(uint32_t, self, 0x17c);
            if (obj != 0) {
                vtable = FIELD(uint32_t, (void *)(uintptr_t)obj, 0);
                fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0);
                CALL_THIS(fn, (void *)(uintptr_t)obj, 1);
            }
        } else {
            prev = FIELD(uint32_t, self, 0x184);
            FIELD(uint32_t, (void *)(uintptr_t)next, 0xc) = prev;
            prev2 = FIELD(uint32_t, self, 0x184);
            next2 = FIELD(uint32_t, self, 0x180);
            FIELD(uint32_t, (void *)(uintptr_t)prev2, 0x8) = next2;
        }
        FIELD(uint32_t, self, 0x184) = 0;
        FIELD(uint32_t, self, 0x180) = 0;
    }
    FIELD(uint32_t, self, 0x17c) = 0;
    FIELD(uint32_t, self, 0x178) = ADDR(BaseRef_Vtable);

    icons = self + 0xe8;
    FIELD(uint32_t, self, 0x174) = ADDR(TextLayoutRef_BaseVtable);
    next = FIELD(uint32_t, self, 0x168);
    if (next != 0) {
        ref = (uint8_t *)(uintptr_t)(next - 1);
        users = *ref;
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            *ref = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, self, 0x168) = 0;
    FIELD(uint32_t, self, 0x16c) = 0;
    FIELD(uint32_t, self, 0x170) = 0;

    FIELD(uint32_t, self, 0xe8) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), (void *)icons, 0x7fffffff);

    CALL(OwnVec_DeleteAll, (void *)(self + 0x144));
    CALL(OwnVec_Clear, (void *)(self + 0x144));
    CALL(AssetList_Destruct, (void *)icons);

    CALL(String_Tidy, (void *)(self + 0xd8), 1);
    FIELD(uint32_t, self, 0x5c) = ADDR(ImageList_Vtable);
    CALL(ImageList_FreeAll, (void *)(self + 0x5c));
    CALL(OwnVec_Clear, (void *)(self + 0xb8));
    CALL(AssetList_Destruct, (void *)(self + 0x5c));

    FIELD(uint32_t, self, 0x4c) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, (void *)(self + 0x4c));
    FIELD(uint32_t, self, 0x4c) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0x48) = ADDR(TextLayoutRef_BaseVtable);
    CALL(String_Tidy, (void *)(self + 0x34), 1);

    FIELD(uint32_t, self, 0x0) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
