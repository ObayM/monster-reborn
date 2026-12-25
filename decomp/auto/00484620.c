#include "../decomp.h"

/* constructs the object and initializes its embedded subobjects and vtables */
GAME_FN(0x484620, THISCALL, uint32_t, LanScreen_Construct, (uint8_t *self)) {
    uint8_t *p;

    FIELD(uint8_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(Screen_Vtable);

    p = self + 0x10;
    CALL(AssetList_Construct, p);
    FIELD(uint32_t, p, 0x00) = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, p + 0x5c);
    FIELD(uint32_t, p, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, p, 0x6c) = 0;
    FIELD(uint32_t, p, 0x78) = 0;
    FIELD(uint32_t, p, 0x74) = 0;
    FIELD(uint32_t, p, 0x70) = 0;

    FIELD(uint8_t, p, 0x7c) = ORIG_STACK(uint8_t, 0x0f);
    CALL(String_Tidy, p + 0x7c, 0);
    FIELD(uint32_t, p, 0x00) = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint8_t, self, 0xa8) = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xb4) = 0;
    FIELD(uint32_t, self, 0xc0) = 0;
    FIELD(uint8_t, self, 0xbc) = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint32_t, self, 0xc4) = 0;
    FIELD(uint32_t, self, 0xc8) = 0;

    CALL(TextInput_Construct, self + 0xdc);

    FIELD(uint8_t, self, 0xbf8) = ORIG_STACK(uint8_t, 0x0f);
    FIELD(uint32_t, self, 0xbfc) = 0;
    FIELD(uint32_t, self, 0xc00) = 0;
    FIELD(uint32_t, self, 0xc04) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(LanScreen_Vtable);

    return (uint32_t)(uintptr_t)self;
}
