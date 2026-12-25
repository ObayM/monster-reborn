#include "../decomp.h"

/* destructor of a large game object: tears down its members in reverse order and resets vtables */
GAME_FN(0x44d500, THISCALL, void, DuelField_Destruct, (uint8_t *self)) {
    uint8_t *edi, *ebx;
    uint32_t loc;

    edi = self + 0x1338;
    FIELD(uint32_t, edi, 0) = ADDR(SharedRef_TutorialVtable);
    CALL(SharedRef_Release, edi);
    FIELD(uint32_t, edi, 0) = ADDR(SharedRef_BaseVtable);

    edi = self + 0x1324;
    FIELD(uint32_t, edi, 0) = ADDR(ObjectList_Vtable);
    loc = (uint32_t)edi;
    CALL(DwordMap_EraseKey, 0x5f3328, &loc);
    CALL(Vector_DestroyAll, edi ? (uint32_t)(edi + 4) : 0);

    edi = self + 0x1304;
    FIELD(uint32_t, edi, 0) = ADDR(SharedRef_PopupVtable);
    CALL(SharedRef_Release, edi);
    FIELD(uint32_t, edi, 0) = ADDR(SharedRef_BaseVtable);

    edi = self + 0x12ec;
    FIELD(uint32_t, edi, 0) = ADDR(ObjectList_Vtable);
    loc = (uint32_t)edi;
    CALL(DwordMap_EraseKey, 0x5f3328, &loc);
    CALL(Vector_DestroyAll, edi ? (uint32_t)(edi + 4) : 0);

    edi = self + 0x12d8;
    FIELD(uint32_t, edi, 0) = ADDR(ObjectList_Vtable);
    loc = (uint32_t)edi;
    CALL(DwordMap_EraseKey, 0x5f3328, &loc);
    CALL(Vector_DestroyAll, edi ? (uint32_t)(edi + 4) : 0);

    edi = self + 0x1230;
    ebx = edi + 0x1c;
    CALL(String_Tidy, ebx + 0x7c, 1);
    CALL(ImageList_Destruct, ebx);
    CALL(ScreenObject_Destruct, edi);

    edi = self + 0x1160;
    CALL(NumberFont_Destruct, edi + 0xc4);
    ebx = edi + 0x38;
    CALL(String_Tidy, ebx + 0x7c, 1);
    CALL(ImageList_Destruct, ebx);
    CALL(ScreenObject_Destruct, edi);

    edi = self + 0x1008;
    CALL(Layout_Destruct, edi + 0xb8);
    CALL(DuelPhaseName_Destruct, edi + 0x10);
    CALL(ScreenObject_Destruct, edi);

    edi = self + 0xe68;
    FIELD(uint32_t, self, 0x1000) = ADDR(DuelPointer_Vtable);
    ebx = edi + 0x10c;
    CALL(String_Tidy, ebx + 0x7c, 1);
    CALL(ImageList_Destruct, ebx);
    CALL(Layout_Destruct, edi + 0x80);
    CALL(Array_DestructEach, edi, 0x40, 2, AT_LifeDisplay_Destruct);

    edi = self + 0x47c;
    CALL(AffectMarks_Destruct, edi + 0x8c0);
    CALL(Array_DestructEach, edi, 0x460, 2, AT_SideViews_Destruct);

    edi = self + 0x310;
    CALL(SharedRef_DestructLayer, edi + 0x15c);
    CALL(ScreenObject_Destruct, edi + 0x140);
    CALL(Layout_Destruct, edi + 0xb4);
    CALL(Layout_Destruct, edi + 0x28);
    CALL(ScreenObject_Destruct, edi);

    edi = self + 0x3c;
    CALL(Control_Destruct, edi + 0x26c);
    CALL(Layout_Destruct, edi + 0x1e0);
    CALL(CardInfo_Destruct, edi);

    FIELD(uint32_t, self, 0x10) = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = 0;
    FIELD(uint32_t, self, 0) = ADDR(Screen_BaseVtable);
}
