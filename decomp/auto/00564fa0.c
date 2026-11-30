#include "../decomp.h"

/* constructor: installs the vtable pointer at [this], then tail-jumps to the rest of the init */
GAME_FN(0x564fa0, THISCALL, uint32_t, Ctor_564fa0, (uint32_t *self)) {
    *self = 0x5dcdc8;
    return CALL_THIS(0x564fe0, self);
}
