#include "../decomp.h"

/* constructor: installs vtable at +0x0 and initializes a critical section at +0x4, returns this */
GAME_FN(0x496610, THISCALL, uint32_t *, Object_Ctor_496610, (uint32_t *self)) {
    self[0] = 0x5dc188;
    CALL_STD(GAME_VAR(uint32_t, 0x5da1b8), self + 1);
    return self;
}
