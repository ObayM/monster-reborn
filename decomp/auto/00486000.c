#include "../decomp.h"

/* constructor: installs the vtable and clears the rest */
GAME_FN(0x486000, THISCALL, void, IntArray_Construct, (uint32_t *self)) {
    self[0] = ADDR(IntArray_Vtable);
    self[1] = 0;
    *(uint8_t *)((uint8_t *)self + 8) = 0;
}
