#include "../decomp.h"

/* constructor: installs vtable, clears the following fields */
GAME_FN(0x486000, THISCALL, void, IntArray_Construct, (uint32_t *self)) {
    self[0] = ADDR(IntArray_Vtable);
    self[1] = 0;
    *(uint8_t *)((uint8_t *)self + 8) = 0;
}
