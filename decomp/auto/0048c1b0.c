#include "../decomp.h"

/* Constructor for a complex game object with multiple vtables and sub-objects. */
GAME_FN(0x48c1b0, THISCALL, uint32_t, Balloon_Construct, (uint8_t *self)) {
    uint8_t stack12 = ORIG_STACK(uint8_t, 0x12);
    uint8_t stack13 = ORIG_STACK(uint8_t, 0x13);
    uint8_t temp[0x10];
    uint8_t secondString[0x10];
    uint8_t firstString[0x10];
    uint32_t argsBuf[4];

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

    FIELD(uint8_t, self, 0x94) = stack12;
    CALL(String_Tidy, self + 0x94, 0);
    FIELD(uint32_t, self, 0x18) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xa8) = ADDR(SharedRef_TextLayoutVtable);
    FIELD(uint32_t, self, 0xb4) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xa4) = ADDR(TextLayoutRef_Vtable);

    uint32_t globalObj = TextLayout_Factory;
    uint32_t vtable = *(uint32_t *)globalObj;
    uint32_t ret = CALL_THIS(((uint32_t *)vtable)[1], globalObj, (uint32_t)temp);
    CALL(SharedRef_Assign, self + 0xa8, ret);
    *(uint32_t *)temp = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, temp);
    *(uint32_t *)temp = ADDR(SharedRef_BaseVtable);

    FIELD(uint32_t, self, 0x00) = ADDR(Balloon_Vtable);
    FIELD(uint32_t, self, 0x0c) = 0x701;
    uint32_t firstStr = CALL(String_Construct, firstString, STR(0x5ec808, "tutorial/popup.txt"), (uint32_t)&stack12);
    uint32_t secondStr = CALL(String_Construct, secondString, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&stack13);

    CALL(String_Concat, (uint32_t)argsBuf, secondStr, firstStr);

    uint32_t subVtbl = FIELD(uint32_t, self, 0x18);
    uint32_t subFn = *(uint32_t *)subVtbl;
    CALL_THIS(subFn, self + 0x18, argsBuf[0], argsBuf[1], argsBuf[2], argsBuf[3]);

    CALL(String_Tidy, secondString, 1);

    uint32_t p = *(uint32_t *)(firstString + 4);
    if (p != 0) {
        uint8_t *ref = (uint8_t *)(p - 1);
        uint8_t c = *ref;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)ref);
        } else {
            *ref = (uint8_t)(c - 1);
        }
    }

    FIELD(uint8_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x11) = 0;
    return (uint32_t)self;
}
