#include "../decomp.h"

/* constructor: initializes the subobject at this+4, then the base at this; returns this */
GAME_FN(0x46a8e0, THISCALL, uint32_t, sub_46a8e0, (uint32_t self)) {
    CALL_THIS(0x4771a0, self + 4);
    CALL_THIS(0x46aa60, self);
    return self;
}
