#include "../decomp.h"

/* builds a tutorial speech balloon: its picture list, its text layout and the popup file it loads */
GAME_FN(0x48c1b0, THISCALL, uint32_t, Balloon_Construct, (uint8_t *self)) {
    uint8_t nameAlloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t prefixAlloc = ORIG_STACK(uint8_t, 0x13);
    uint8_t createdRef[0x10];   /* the SharedRef the factory fills in */
    uint8_t prefixString[0x10];
    uint8_t nameString[0x10];
    uint32_t joinedName[4];     /* the joined file name, a String passed on by value */

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x14) = 0;

    CALL(AssetList_Construct, self + 0x18);
    FIELD(uint32_t, self, 0x18) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, self + 0x74);
    FIELD(uint32_t, self, 0x18) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, self, 0x84) = 0;
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x8c) = 0;
    FIELD(uint32_t, self, 0x88) = 0;

    FIELD(uint8_t, self, 0x94) = nameAlloc;
    CALL(String_Tidy, self + 0x94, 0);
    FIELD(uint32_t, self, 0x18) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xa8) = ADDR(SharedRef_TextLayoutVtable);
    FIELD(uint32_t, self, 0xb4) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xa4) = ADDR(TextLayoutRef_Vtable);

    uint32_t factory = TextLayout_Factory;
    uint32_t factoryVtbl = *(uint32_t *)factory;
    uint32_t created = CALL_THIS(((uint32_t *)factoryVtbl)[1], factory, (uint32_t)createdRef);
    CALL(SharedRef_Assign, self + 0xa8, created);
    *(uint32_t *)createdRef = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, createdRef);
    *(uint32_t *)createdRef = ADDR(BaseRef_Vtable);

    FIELD(uint32_t, self, 0x00) = ADDR(Balloon_Vtable);
    FIELD(uint32_t, self, 0x0c) = 0x701;
    uint32_t nameStr = CALL(String_Construct, nameString, STR(0x5ec808, "tutorial/popup.txt"), (uint32_t)&nameAlloc);
    uint32_t prefixStr = CALL(String_Construct, prefixString, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&prefixAlloc);

    CALL(String_Concat, (uint32_t)joinedName, prefixStr, nameStr);

    uint32_t layoutVtbl = FIELD(uint32_t, self, 0x18);
    uint32_t loadFn = *(uint32_t *)layoutVtbl;
    CALL_THIS(loadFn, self + 0x18, joinedName[0], joinedName[1], joinedName[2], joinedName[3]);

    CALL(String_Tidy, prefixString, 1);

    /* lets go of the name string's text, as Text_Release does */
    uint32_t text = *(uint32_t *)(nameString + 4);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, (uint32_t)users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }

    FIELD(uint8_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x11) = 0;
    return (uint32_t)self;
}
