#include "../decomp.h"

/* constructor: installs the vtable and zeroes the handle field */
GAME_FN(0x54d420, THISCALL, void *, Mutex_Construct, (void *self))
{
    *(uint32_t *)self = ADDR(Mutex_Vtable);
    FIELD(uint32_t, self, 4) = 0;
    return self;
}
