#include "../decomp.h"

/* Initializes a large game object and its contained subobjects. */
GAME_FN(0x448400, THISCALL, uint32_t, ListScreen_Destruct, (uint8_t *self)) {
    uint8_t *p;
    uint32_t v;

    FIELD(uint32_t, self, 0x000) = ADDR(ListScreen_Vtable);

    p = self + 0xfd4;
    FIELD(uint32_t, p, 0) = ADDR(PanelRef_Vtable);
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = ADDR(BaseRef_Vtable);

    p = self + 0xfc4;
    FIELD(uint32_t, p, 0) = ADDR(NoticeWindowRef_Vtable);
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = ADDR(BaseRef_Vtable);

    p = self + 0xfb4;
    FIELD(uint32_t, p, 0) = ADDR(QuestionWindowRef_Vtable);
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = ADDR(BaseRef_Vtable);

    p = self + 0xf9c;
    FIELD(uint32_t, p, 0) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0xf98) = ADDR(TextLayoutRef_BaseVtable);

    p = self + 0xf88;
    FIELD(uint32_t, p, 0) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0xf84) = ADDR(TextLayoutRef_BaseVtable);

    CALL(SharedRef_DestructInput, self + 0xf58);
    CALL(Layout_Destruct, self + 0xecc);
    CALL(ScreenObject_Destruct, self + 0xebc);

    CALL(SharedRef_DestructInput, self + 0xe90);
    CALL(Layout_Destruct, self + 0xe04);
    CALL(ScreenObject_Destruct, self + 0xdf4);

    p = self + 0xde4;
    FIELD(uint32_t, p, 0) = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = ADDR(BaseRef_Vtable);

    p = self + 0xdd4;
    FIELD(uint32_t, p, 0) = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    CALL(SharedRef_Release, p);
    FIELD(uint32_t, p, 0) = ADDR(BaseRef_Vtable);

    CALL(Vector_DestroyAll, self + 0xdc4);

    CALL(TextInput_Destruct, self + 0x3c4);
    CALL(TextSprite_Destruct, self + 0x2e8);
    CALL(Vector_Free, self + 0x2d8);
    CALL(String_Tidy, self + 0x2c0, 1);
    CALL(String_Tidy, self + 0x298, 1);
    CALL(String_Tidy, self + 0x288, 1);

    v = FIELD(uint32_t, self, 0x278);
    CALL(Mem_Free, v);
    FIELD(uint32_t, self, 0x278) = 0;
    FIELD(uint32_t, self, 0x27c) = 0;
    FIELD(uint32_t, self, 0x280) = 0;
    CALL(Surface_Destruct, self + 0x1e0);

    CALL(Layout_Destruct, self + 0x154);
    FIELD(uint32_t, self, 0xf0) = ADDR(Control_Vtable);
    CALL(SharedRef_DestructMouse, self + 0xf4);

    return CALL(UiObject_Destruct, self);
}
