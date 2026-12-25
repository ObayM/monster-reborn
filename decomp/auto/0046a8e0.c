#include "../decomp.h"

/* constructor: initializes the subobject at this+4, then the base at this; returns this */
GAME_FN(0x46a8e0, THISCALL, uint32_t, SelectBox_Construct, (uint32_t self)) {
    CALL(DashRect_Construct, self + 4);
    CALL(SelectBox_Reset, self);
    return self;
}
