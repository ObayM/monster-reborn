#include "../decomp.h"

/* constructor: installs the vtable at Mutex_Vtable and zeroes the field at +0x04 */
GAME_FN(0x54d420, THISCALL, void *, Mutex_Construct, (void *self))
{
    *(uint32_t *)self = ADDR(Mutex_Vtable);
    *(uint32_t *)((uint8_t *)self + 0x4) = 0;
    return self;
}
