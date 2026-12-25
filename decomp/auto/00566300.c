#include "../decomp.h"

GAME_FN(0x566300, THISCALL, uint32_t, KeyBindings_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = (ADDR(Timer_Vtable) + 0x4);
    return CALL(Array_DestructEach, (char *)self + 0x48, 0x10, 0x58, AT_Vector_FreeEntries);
}
