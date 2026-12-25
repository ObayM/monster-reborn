#include "../decomp.h"

/* resets vtable to the base class and releases the owned object if marked owned */
GAME_FN(0x549d50, THISCALL, uint32_t, IntArray_Destruct, (uint8_t *self)) {
    uint32_t eax = FIELD(uint32_t, self, 0x4);
    FIELD(uint32_t, self, 0x0) = ADDR(IntArray_Vtable);
    if (eax != 0 && FIELD(uint8_t, self, 0x8) != 0) {
        eax = CALL(Mem_Free, eax);
        FIELD(uint8_t, self, 0x8) = 0;
    }
    FIELD(uint32_t, self, 0x4) = 0;
    return eax;
}
