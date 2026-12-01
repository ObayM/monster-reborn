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
    FIELD(uint32_t, self, 0) = 0x5dc8b0;
    CALL_THIS(0x544b20, self, 0x10);
    CALL_THIS(0x544b60, self, 0x14);
    CALL_THIS(0x544b80, self, 0);
    CALL_THIS(0x544b30, self, 0xffffff);
    CALL_THIS(0x544b40, self, 0x808080);
    CALL_THIS(0x544b50, self, 0xffffffff);
    CALL_THIS(0x544ac0, self, 2);
    CALL_THIS(0x544b70, self, 0x12c);
    CALL_THIS(0x5451b0, self, 0);
    CALL_THIS(0x5451c0, self, 0);
    CALL_THIS(0x5451d0, self, 0);
    CALL_THIS(0x5451e0, self, 2, 2);
    return self;
}
