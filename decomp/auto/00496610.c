#include "../decomp.h"

/* constructor: installs vtable at +0x0 and initializes a critical section at +0x4, returns this */
GAME_FN(0x496610, THISCALL, uint32_t *, Lockable_Construct, (uint32_t *self)) {
    self[0] = ADDR(Lockable_Vtable);
    WIN32(InitializeCriticalSection, self + 1);
    return self;
}
