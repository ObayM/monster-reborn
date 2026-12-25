#include "../decomp.h"

/* constructor for a game object (vtable Panel_Vtable) with an embedded sub-object at +0x10 */
GAME_FN(0x461480, THISCALL, uint8_t *, Panel_Construct, (uint8_t *self)) {
    uint8_t uninit_byte = ORIG_STACK(uint8_t, 0xf);
    uint32_t a = 0, b = 0;
    uint8_t *sub = self + 0x10;

    CALL(ScreenObject_Construct, self, 1);
    CALL(AssetList_Construct, sub);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, sub + 0x5c);
    FIELD(uint32_t, sub, 0) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = uninit_byte;
    CALL(String_Tidy, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = ADDR(Layout_Vtable);
    FIELD(uint8_t, self, 0xb8) = 0;
    FIELD(uint32_t, self, 0xbc) = 0;
    FIELD(uint32_t, self, 0xc0) = 0x80;
    FIELD(uint32_t, self, 0xc4) = 0;
    FIELD(uint8_t, self, 0xc8) = 1;
    FIELD(uint32_t, self, 0xcc) = 0x3e8;
    FIELD(uint8_t, self, 0xd8) = 0;
    FIELD(uint8_t, self, 0xd9) = 0;
    FIELD(uint8_t, self, 0xdc) = uninit_byte;
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0;
    FIELD(uint32_t, self, 0) = ADDR(Panel_Vtable);
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;
    {
        uint32_t obj = (uint32_t)Mouse_Object;
        uint32_t fn = ((uint32_t *)*(uint32_t *)obj)[1];
        CALL_THIS(fn, obj, &a, &b);
    }
    FIELD(uint32_t, self, 0xb0) = a;
    FIELD(uint32_t, self, 0xb4) = b;
    return self;
}
