#include "../decomp.h"

/* destructor for a large game object: resets vtables, destroys sub-objects and frees its buffers */
GAME_FN(0x4597d0, THISCALL, void, TextLayout_Destruct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x00) = ADDR(TextLayout_Vtable);

    FIELD(uint32_t, self, 0x3b4) = ADDR(SharedRef_TextPictureVtable);
    CALL(SharedRef_ResetImage, self + 0x3b4);
    FIELD(uint32_t, self, 0x3b4) = ADDR(SharedRef_BaseVtable);

    FIELD(uint32_t, self, 0x3a0) = ADDR(SharedRef_StringListVtable);
    CALL(SharedRef_ReleaseStringList, self + 0x3a0);
    FIELD(uint32_t, self, 0x3a0) = ADDR(SharedRef_BaseVtable);

    FIELD(uint32_t, self, 0x38c) = ADDR(SharedRef_TextObjectVtable);
    CALL(SharedRef_Release, self + 0x38c);
    FIELD(uint32_t, self, 0x38c) = ADDR(SharedRef_BaseVtable);
    CALL(String_Tidy, self + 0x364, 1);

    CALL(Mem_Free, FIELD(uint32_t, self, 0x358));
    FIELD(uint32_t, self, 0x358) = 0;
    FIELD(uint32_t, self, 0x35c) = 0;
    FIELD(uint32_t, self, 0x360) = 0;

    CALL(Mem_Free, FIELD(uint32_t, self, 0x200));
    FIELD(uint32_t, self, 0x200) = 0;
    FIELD(uint32_t, self, 0x204) = 0;
    FIELD(uint32_t, self, 0x208) = 0;

    CALL(Array_DestructEach, self + 0xfc, 0x10, 0x10, AT_Vector_Free);

    CALL_THIS(AT_Vector_FreeOwnedRange, self + 0xec, FIELD(uint32_t, self, 0xf0), FIELD(uint32_t, self, 0xf4));
    CALL(Mem_Free, FIELD(uint32_t, self, 0xf0));
    FIELD(uint32_t, self, 0xf0) = 0;
    FIELD(uint32_t, self, 0xf4) = 0;
    FIELD(uint32_t, self, 0xf8) = 0;

    CALL(TextStyle_Destroy, self + 0x7c);
    CALL(TextStyle_Destroy, self + 0xc);

    FIELD(uint32_t, self, 0x00) = ADDR(TextLayoutRef_BaseVtable);
}
