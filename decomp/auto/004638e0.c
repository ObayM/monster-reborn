#include "../decomp.h"

/* initialises an object (vtable Label_Vtable) and lazily creates the shared manager at Label_Pictures */
GAME_FN(0x4638e0, THISCALL, uint32_t *, Label_Construct, (uint32_t *self)) {
    CALL(ScreenObject_Construct, self, 1);
    CALL(Surface_Construct, (uint8_t *)self + 0x10);

    FIELD(uint8_t,  self, 0xac) = 1;
    FIELD(uint32_t, self, 0x9c) = 0xffffffff;
    FIELD(uint32_t, self, 0xa8) = 0xffffffff;
    FIELD(uint8_t,  self, 0xc0) = 0;
    FIELD(uint8_t,  self, 0xc1) = 0;
    FIELD(uint8_t,  self, 0xc2) = 0;
    FIELD(uint8_t,  self, 0xc3) = 0;
    FIELD(uint8_t,  self, 0xc4) = 1;
    FIELD(uint32_t, self, 0xc8) = 0;
    FIELD(uint8_t,  self, 0xcd) = 1;
    FIELD(uint8_t,  self, 0xce) = 0;
    FIELD(uint8_t,  self, 0xd4) = 0;
    FIELD(uint8_t,  self, 0xd5) = 1;
    FIELD(uint32_t, self, 0x00) = ADDR(Label_Vtable);
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xb4) = 0x10000;
    FIELD(uint32_t, self, 0xb0) = 0x10000;

    {
        int32_t old = GAME_VAR(int32_t, ADDR(Label_Users));
        GAME_VAR(int32_t, ADDR(Label_Users)) = old + 1;
        if (old == 0) {
            uint32_t p = CALL(Mem_Alloc, 0x8c);
            if (p != 0) {
                CALL(AssetList_Construct, p);
                uint8_t b = ORIG_STACK(uint8_t, 0xb);
                FIELD(uint8_t,  p, 0x5c) = b;
                FIELD(uint32_t, p, 0x60) = 0;
                FIELD(uint32_t, p, 0x64) = 0;
                FIELD(uint32_t, p, 0x68) = 0;
                FIELD(uint8_t,  p, 0x6c) = 0;
                FIELD(uint32_t, p, 0x78) = 0;
                FIELD(uint32_t, p, 0x74) = 0;
                FIELD(uint32_t, p, 0x70) = 0;
                FIELD(uint8_t,  p, 0x7c) = b;
                FIELD(uint32_t, p, 0x80) = 0;
                FIELD(uint32_t, p, 0x84) = 0;
                FIELD(uint32_t, p, 0x88) = 0;
                FIELD(uint32_t, p, 0x00) = ADDR(Layout_Vtable);
            }
            Label_Pictures = p;
        }
    }

    {
        uint32_t g = (uint32_t)Mouse_Object;
        FIELD(uint8_t,  self, 0xd6) = 0;
        FIELD(uint32_t, self, 0xd0) = g;
    }
    return self;
}
