#include "../decomp.h"

static void destroy_array_484090(uint8_t *p) {
    uint32_t first = FIELD(uint32_t, p, 0x4);
    uint32_t last = FIELD(uint32_t, p, 0x8);
    CALL_THIS(AT_Vector_DestroyRefs, p, first, last);
    uint32_t begin = FIELD(uint32_t, p, 0x4);
    CALL(Mem_Free, begin);
    FIELD(uint32_t, p, 0x4) = 0;
    FIELD(uint32_t, p, 0x8) = 0;
    FIELD(uint32_t, p, 0xc) = 0;
}

static void release_shared_inline_484090(uint8_t *p) {
    uint32_t next = FIELD(uint32_t, p, 0x8);
    if (next != 0) {
        if (next == (uint32_t)(uintptr_t)p) {
            uint32_t obj = FIELD(uint32_t, p, 0x4);
            if (obj != 0) {
                uint8_t *objp = (uint8_t *)(uintptr_t)obj;
                uint32_t vtbl = FIELD(uint32_t, objp, 0x0);
                uint32_t fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vtbl, 0x0);
                CALL_THIS(fn, objp, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, p, 0xc);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)next, 0xc) = prev;
            /* both are read again, the store above may have moved them */
            uint32_t prev2 = *(volatile uint32_t *)(p + 0xc);
            uint32_t next2 = *(volatile uint32_t *)(p + 0x8);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)prev2, 0x8) = next2;
        }
        FIELD(uint32_t, p, 0xc) = 0;
        FIELD(uint32_t, p, 0x8) = 0;
    }
}

/* destructor-like cleanup for the large game object */
GAME_FN(0x484090, THISCALL, uint32_t, DeckScreen_Destruct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x0) = ADDR(DeckTable_Vtable);

    destroy_array_484090(self + 0xbe0);

    uint8_t *edi = self + 0xa7c;
    CALL(Surface_Destruct, edi + 0xa0);
    uint8_t *ebp = edi + 0x14;
    CALL(String_Tidy, ebp + 0x7c, 1);
    CALL(ImageList_Destruct, ebp);
    CALL(ScreenObject_Destruct, edi);

    destroy_array_484090(self + 0xa68);

    uint8_t *p = self + 0xa58;
    FIELD(uint32_t, p, 0x0) = ADDR(SharedRef_SideBalanceVtable);
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0x0) = ADDR(SharedRef_BaseVtable);

    p = self + 0xa48;
    FIELD(uint32_t, p, 0x0) = ADDR(PanelRef_Vtable);
    release_shared_inline_484090(p);
    FIELD(uint32_t, p, 0x4) = 0;
    FIELD(uint32_t, p, 0x0) = ADDR(SharedRef_BaseVtable);

    CALL(Array_DestructEach, (uint32_t)(uintptr_t)(self + 0x964), 0x18, 9, AT_Vector_FreeEntries);
    CALL(Array_DestructEach, (uint32_t)(uintptr_t)(self + 0x8f4), 0x1c, 4, AT_NamedEntry_Destruct);
    CALL(Array_DestructEach, (uint32_t)(uintptr_t)(self + 0x20c), 0xd8, 8, AT_Label_Destruct);

    uint8_t *edi114 = self + 0x114;
    CALL(String_Tidy, edi114 + 0x7c, 1);
    FIELD(uint32_t, edi114, 0x0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), edi114, 0x7fffffff);

    uint8_t *ebp114 = edi114 + 0x5c;
    CALL(OwnVec_DeleteAll, ebp114);
    CALL(OwnVec_Clear, ebp114);
    CALL(AssetList_Destruct, edi114);

    CALL(Array_DestructEach, (uint32_t)(uintptr_t)(self + 0xb0), 0x10, 4, AT_Vector_DestroyAll);
    CALL(Array_DestructEach, (uint32_t)(uintptr_t)(self + 0x70), 0x10, 4, AT_Vector_DestroyAll);

    p = self + 0x60;
    FIELD(uint32_t, p, 0x0) = STR(0x5db7f8, "p}G");
    release_shared_inline_484090(p);
    FIELD(uint32_t, p, 0x4) = 0;
    FIELD(uint32_t, p, 0x0) = ADDR(SharedRef_BaseVtable);

    return CALL(Array_DestructEach, (uint32_t)(uintptr_t)(self + 0x20), 0x10, 4, AT_Vector_DestroyAll);
}
