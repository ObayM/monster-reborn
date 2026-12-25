#include "../decomp.h"

/* Constructs the large game object, initializing base classes, subobjects, path strings and final fields. */
GAME_FN(0x442640, THISCALL, uint32_t, AttributeDialog_Construct, (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t tmp[4], str1[4], str2[4], path[4];
    uint8_t alloc;

    CALL(Popup_Construct, self);

    FIELD(uint8_t, self, 0x34) = (uint8_t)arg1;
    CALL(String_Tidy, self + 0x34, 0);

    CALL(TextStyle_ConstructHolder, self + 0x48);
    CALL(Layout_Construct, self + 0x5c);

    FIELD(uint32_t, self, 0) = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, arg1, 0);

    /* from here the arg1 slot is reused as a scratch pointer */
    uint8_t *list = self + 0xe8;
    arg1 = (uint32_t)(uintptr_t)list;
    CALL(AssetList_Construct, list);
    FIELD(uint32_t, list, 0) = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, list + 0x5c);
    FIELD(uint32_t, list, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, list, 0x6c) = 0;
    FIELD(uint32_t, list, 0x78) = 0;
    FIELD(uint32_t, list, 0x74) = 0;
    FIELD(uint32_t, list, 0x70) = 0;

    FIELD(uint8_t, list, 0x7c) = (uint8_t)arg1;
    CALL(String_Tidy, list + 0x7c, 0);
    FIELD(uint32_t, list, 0) = ADDR(Layout_Vtable);

    arg1 = (uint32_t)(uintptr_t)(self + 0x174);
    FIELD(uint32_t, self, 0x17c) = 0;
    FIELD(uint32_t, self, 0x178) = ADDR(SharedRef_TextLayoutVtable);
    FIELD(uint32_t, self, 0x184) = 0;
    FIELD(uint32_t, self, 0x180) = 0;
    FIELD(uint32_t, self, 0x174) = ADDR(TextLayoutRef_Vtable);

    uint32_t glob = TextLayout_Factory;
    uint32_t name = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, glob, 0), 4), glob, tmp);
    CALL(SharedRef_Assign, self + 0x178, name);

    tmp[0] = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, tmp);
    tmp[0] = ADDR(BaseRef_Vtable);

    uint32_t a2 = FIELD(uint32_t, self, 0x30) + 0x40;
    uint32_t a1 = FIELD(uint32_t, self, 0x2c);
    FIELD(uint32_t, self, 0) = ADDR(AttributeDialog_Vtable);
    CALL(Dialog_FitSize, self, a1, a2);

    uint32_t r1 = CALL(String_Construct, str1, STR(0x5eb8b4, "duel/card/icon.txt"), &arg1);
    uint32_t r2 = CALL(String_Construct, str2, STR(0x5eb5e0, "Mege/y/"), &alloc);
    CALL(String_Concat, path, r2, r1);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, list, 0), 0), list, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, str2, 1);
    CALL(String_Tidy, str1, 1);

    FIELD(uint32_t, self, 0x188) = 0xffffffff;
    FIELD(uint32_t, self, 0x18c) = 0xffffffff;
    FIELD(uint32_t, self, 0x190) = 0;
    FIELD(uint32_t, self, 0x198) = arg2;
    FIELD(uint32_t, self, 0x194) = 0;
    FIELD(uint32_t, self, 0x19c) = arg3;

    return (uint32_t)self;
}
