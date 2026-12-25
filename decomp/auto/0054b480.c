#include "../decomp.h"

/* constructor: initialises a object (base ctor at OverHook_Construct, then vtables and fields) */
GAME_FN(0x54b480, THISCALL, uint32_t *, SoftCursor_Construct, (uint32_t *self)) {
    CALL(OverHook_Construct, self);
    FIELD(uint32_t, self, 0x14) = ADDR(SharedRef_LayerVtable);
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(SoftCursor_Vtable);
    FIELD(uint8_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x11) = 1;
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x24) = CALL(WinApp_GetCurrentWindow);
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint32_t, self, 0x30) = 0;
    FIELD(uint32_t, self, 0x34) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x38) = 0;
    return self;
}
