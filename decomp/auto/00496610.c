#include "../decomp.h"

/* constructor: installs vtable at +0x0 and initializes a critical section at +0x4, returns this */
GAME_FN(0x496610, THISCALL, uint32_t *, Object_Ctor_496610, (uint32_t *self)) {
    self[0] = STR(0x5dc188, "0fI");
    WIN32(InitializeCriticalSection, self + 1);
    return self;
}
