#include "../decomp.h"

/* tears a text layout down: unlinks its shared refs and frees every buffer it holds */
GAME_FN(0x5632f0, THISCALL, uint32_t, Text_Destroy, (uint8_t *self)) {
    uint8_t *ref;
    uint32_t next, prev, obj, vtbl;

    FIELD(uint32_t, self, 0x0) = ADDR(Text_Vtable);

    ref = self + 0x3b4; /* the picture ref */
    FIELD(uint32_t, ref, 0x0) = ADDR(TextPictureRef_Vtable);
    next = FIELD(uint32_t, ref, 0x8);
    if (next != 0) {
        if (next == (uint32_t)(uintptr_t)ref) {
            obj = FIELD(uint32_t, ref, 0x4);
            if (obj != 0) {
                vtbl = *(uint32_t *)(uintptr_t)obj;
                CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 4), (uint8_t *)(uintptr_t)obj, 1);
            }
        } else {
            prev = FIELD(uint32_t, ref, 0xc);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)next, 0xc) = prev;
            prev = FIELD(uint32_t, ref, 0xc);
            next = FIELD(uint32_t, ref, 0x8);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)prev, 0x8) = next;
        }
        FIELD(uint32_t, ref, 0xc) = 0;
        FIELD(uint32_t, ref, 0x8) = 0;
    }
    FIELD(uint32_t, ref, 0x4) = 0;
    FIELD(uint32_t, ref, 0x0) = ADDR(BaseRef_Vtable);

    ref = self + 0x3a0; /* the string list ref */
    FIELD(uint32_t, ref, 0x0) = ADDR(StringListRef_Vtable);
    next = FIELD(uint32_t, ref, 0x8);
    if (next != 0) {
        if (next == (uint32_t)(uintptr_t)ref) {
            obj = FIELD(uint32_t, ref, 0x4);
            if (obj != 0) {
                CALL(StringList_Delete, (uint8_t *)(uintptr_t)obj, 1);
            }
        } else {
            prev = FIELD(uint32_t, ref, 0xc);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)next, 0xc) = prev;
            prev = FIELD(uint32_t, ref, 0xc);
            next = FIELD(uint32_t, ref, 0x8);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)prev, 0x8) = next;
        }
        FIELD(uint32_t, ref, 0xc) = 0;
        FIELD(uint32_t, ref, 0x8) = 0;
    }
    FIELD(uint32_t, ref, 0x4) = 0;
    FIELD(uint32_t, ref, 0x0) = ADDR(BaseRef_Vtable);

    ref = self + 0x38c; /* the object ref */
    FIELD(uint32_t, ref, 0x0) = ADDR(TextObjectRef_Vtable);
    CALL(SharedRef_Release, ref);
    FIELD(uint32_t, ref, 0x0) = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, self + 0x364, 1);

    {
        uint32_t v = FIELD(uint32_t, self, 0x358);
        CALL(Mem_Free, v);
        FIELD(uint32_t, self, 0x358) = 0;
        FIELD(uint32_t, self, 0x35c) = 0;
        FIELD(uint32_t, self, 0x360) = 0;
    }
    {
        uint32_t v = FIELD(uint32_t, self, 0x200);
        CALL(Mem_Free, v);
        FIELD(uint32_t, self, 0x200) = 0;
        FIELD(uint32_t, self, 0x204) = 0;
        FIELD(uint32_t, self, 0x208) = 0;
    }

    CALL(Array_DestructEach, (uint32_t)(uintptr_t)(self + 0xfc), 0x10, 0x10, AT_Vector_Free);

    {
        uint8_t *slot = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xf0);
        uint8_t *end = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xf4);
        while (slot != end) {
            CALL(ThreadTable_FreeSlot, slot);
            slot += 8;
        }
        {
            uint32_t v = FIELD(uint32_t, self, 0xf0);
            CALL(Mem_Free, v);
            FIELD(uint32_t, self, 0xf0) = 0;
            FIELD(uint32_t, self, 0xf4) = 0;
            FIELD(uint32_t, self, 0xf8) = 0;
        }
    }

    CALL(TextStyle_Destroy, self + 0x7c);
    return CALL(TextStyle_Destroy, self + 0xc);
}
