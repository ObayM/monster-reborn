#include "../decomp.h"

/* constructor: initializes two vector-like members, sets vtable 0x5dc8b0, and applies default settings */
GAME_FN(0x544940, THISCALL, uint32_t, sub_544940, (uint32_t self)) {
    uint8_t pad = ORIG_STACK(uint8_t, 0xb);
    FIELD(uint8_t, self, 0x4) = pad;
    FIELD(uint32_t, self, 0x8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x28) = pad;
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint32_t, self, 0x30) = 0;
    FIELD(uint32_t, self, 0x34) = 0;
    FIELD(uint32_t, self, 0) = STR(0x5dc8b0, " JT");
    CALL(sub_544b20, self, 0x10);
    CALL(SetField38_544b60, self, 0x14);
    CALL(Font_SetByIndex, self, 0);
    CALL(Obj_SetField18, self, 0xffffff);
    CALL(sub_544b40, self, 0x808080);
    CALL(sub_544b50, self, 0xffffffff);
    CALL(Obj_SetMode, self, 2);
    CALL(sub_544b70, self, 0x12c);
    CALL(sub_5451b0, self, 0);
    CALL(SetByte_5451c0, self, 0);
    CALL(SetField42_5451d0, self, 0);
    CALL(sub_5451e0, self, 2, 2);
    return self;
}
