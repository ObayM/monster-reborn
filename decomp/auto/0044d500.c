#include "../decomp.h"

/* destructor of a large game object: tears down its members in reverse order and resets vtables */
GAME_FN(0x44d500, THISCALL, void, DuelField_Destruct, (uint8_t *self)) {
    uint8_t *object, *pictures;
    uint32_t key;

    object = self + 0x1338;
    FIELD(uint32_t, object, 0) = ADDR(TutorialRef_Vtable);
    CALL(SharedRef_Release, object);
    FIELD(uint32_t, object, 0) = ADDR(BaseRef_Vtable);

    object = self + 0x1324;
    FIELD(uint32_t, object, 0) = ADDR(ObjectList_Vtable);
    key = (uint32_t)object;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), &key);
    CALL(Vector_DestroyAll, object ? (uint32_t)(object + 4) : 0);

    object = self + 0x1304;
    FIELD(uint32_t, object, 0) = ADDR(PopupRef_Vtable);
    CALL(SharedRef_Release, object);
    FIELD(uint32_t, object, 0) = ADDR(BaseRef_Vtable);

    object = self + 0x12ec;
    FIELD(uint32_t, object, 0) = ADDR(ObjectList_Vtable);
    key = (uint32_t)object;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), &key);
    CALL(Vector_DestroyAll, object ? (uint32_t)(object + 4) : 0);

    object = self + 0x12d8;
    FIELD(uint32_t, object, 0) = ADDR(ObjectList_Vtable);
    key = (uint32_t)object;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), &key);
    CALL(Vector_DestroyAll, object ? (uint32_t)(object + 4) : 0);

    object = self + 0x1230;
    pictures = object + 0x1c;
    CALL(String_Tidy, pictures + 0x7c, 1);
    CALL(ImageList_Destruct, pictures);
    CALL(ScreenObject_Destruct, object);

    object = self + 0x1160;
    CALL(NumberFont_Destruct, object + 0xc4);
    pictures = object + 0x38;
    CALL(String_Tidy, pictures + 0x7c, 1);
    CALL(ImageList_Destruct, pictures);
    CALL(ScreenObject_Destruct, object);

    object = self + 0x1008;
    CALL(Layout_Destruct, object + 0xb8);
    CALL(DuelPhaseName_Destruct, object + 0x10);
    CALL(ScreenObject_Destruct, object);

    object = self + 0xe68;
    FIELD(uint32_t, self, 0x1000) = ADDR(DuelPointer_Vtable);
    pictures = object + 0x10c;
    CALL(String_Tidy, pictures + 0x7c, 1);
    CALL(ImageList_Destruct, pictures);
    CALL(Layout_Destruct, object + 0x80);
    CALL(Array_DestructEach, object, 0x40, 2, AT_LifeDisplay_Destruct);

    object = self + 0x47c;
    CALL(AffectMarks_Destruct, object + 0x8c0);
    CALL(Array_DestructEach, object, 0x460, 2, AT_SideViews_Destruct);

    object = self + 0x310;
    CALL(SharedRef_DestructLayer, object + 0x15c);
    CALL(ScreenObject_Destruct, object + 0x140);
    CALL(Layout_Destruct, object + 0xb4);
    CALL(Layout_Destruct, object + 0x28);
    CALL(ScreenObject_Destruct, object);

    object = self + 0x3c;
    CALL(Control_Destruct, object + 0x26c);
    CALL(Layout_Destruct, object + 0x1e0);
    CALL(CardInfo_Destruct, object);

    FIELD(uint32_t, self, 0x10) = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = 0;
    FIELD(uint32_t, self, 0) = ADDR(Screen_BaseVtable);
}
