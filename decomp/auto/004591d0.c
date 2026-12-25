#include "../decomp.h"

/* constructor/initializer for a large game object, setting up vtables, subobjects, and fields */
GAME_FN(0x4591d0, THISCALL, uint32_t, TextLayout_Construct, (uint8_t *self)) {
    uint8_t u1, u2;
    uint32_t i;

    FIELD(uint32_t, self, 0x00) = ADDR(TextLayoutRef_BaseVtable);
    CALL(TextStyle_Init, self + 0x0c);
    FIELD(uint32_t, self, 0x0c) = ADDR(TextStyle_Vtable);
    FIELD(uint32_t, self, 0x1c) = 0;

    CALL(TextStyle_Init, self + 0x7c);
    FIELD(uint32_t, self, 0x7c) = ADDR(TextStyle_Vtable);
    FIELD(uint32_t, self, 0x8c) = 0;

    u1 = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint32_t, self, 0xf0) = 0;
    FIELD(uint8_t, self, 0xec) = u1;
    FIELD(uint32_t, self, 0xf4) = 0;
    FIELD(uint32_t, self, 0xf8) = 0;

    CALL(Array_ConstructEach, self + 0xfc, 0x10, 0x10, AT_Vector_ConstructElement, AT_Vector_Free);

    u2 = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint8_t, self, 0x1fc) = u2;
    FIELD(uint32_t, self, 0x200) = 0;
    FIELD(uint32_t, self, 0x204) = 0;
    FIELD(uint32_t, self, 0x208) = 0;

    FIELD(uint8_t, self, 0x354) = u2;
    FIELD(uint32_t, self, 0x358) = 0;
    FIELD(uint32_t, self, 0x35c) = 0;
    FIELD(uint32_t, self, 0x360) = 0;

    FIELD(uint8_t, self, 0x364) = u2;
    FIELD(uint32_t, self, 0x368) = 0;
    FIELD(uint32_t, self, 0x36c) = 0;
    FIELD(uint32_t, self, 0x370) = 0;

    FIELD(uint32_t, self, 0x390) = 0;
    FIELD(uint32_t, self, 0x38c) = ADDR(SharedRef_TextObjectVtable);
    FIELD(uint32_t, self, 0x398) = 0;
    FIELD(uint32_t, self, 0x394) = 0;

    FIELD(uint32_t, self, 0x3a4) = 0;
    FIELD(uint32_t, self, 0x3a0) = ADDR(SharedRef_StringListVtable);
    FIELD(uint32_t, self, 0x3ac) = 0;
    FIELD(uint32_t, self, 0x3a8) = 0;

    FIELD(uint32_t, self, 0x3b8) = 0;
    FIELD(uint32_t, self, 0x3b4) = ADDR(SharedRef_TextPictureVtable);
    FIELD(uint32_t, self, 0x3c0) = 0;
    FIELD(uint32_t, self, 0x3bc) = 0;

    FIELD(uint32_t, self, 0x00) = ADDR(TextLayout_Vtable);
    FIELD(uint8_t, self, 0x20c) = 0;
    FIELD(uint8_t, self, 0x30c) = 1;
    FIELD(uint32_t, self, 0x374) = 0;
    FIELD(uint32_t, self, 0x378) = 0;
    FIELD(uint8_t, self, 0x380) = 0;
    FIELD(uint32_t, self, 0x384) = 0x00808080;
    FIELD(uint32_t, self, 0x388) = 0xffffffff;
    FIELD(uint32_t, self, 0x39c) = 0;

    for (i = 0; i < 0x10; ++i) {
        FIELD(uint32_t, self, 0x314 + i * 4) = 0;
    }

    FIELD(uint8_t, self, 0x3b0) = 0;
    FIELD(uint8_t, self, 0x3c4) = 0;

    return (uint32_t)self;
}
