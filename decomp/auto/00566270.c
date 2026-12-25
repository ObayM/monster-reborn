#include "../decomp.h"

/* constructor: sets up an array of 0x10 elements of size 0x58, installs vtable, runs two init helpers */
GAME_FN(0x566270, THISCALL, uint32_t, KeyBindings_Construct, (uint32_t self)) {
    CALL(Array_ConstructEach, self + 0x48, 0x10, 0x58, AT_Vector_Construct, AT_Vector_FreeEntries);
    FIELD(uint32_t, self, 0) = (ADDR(Timer_Vtable) + 0x4);
    CALL(KeyBindings_ClearDevices, self);
    CALL(KeyBindings_Clear, self);
    FIELD(uint8_t, self, 0x5c8) = 0;
    return self;
}
