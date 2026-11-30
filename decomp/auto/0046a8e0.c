#include "../decomp.h"

/* constructor: initialize member at +4, then initialize self via sub_46aa60; returns self */
GAME_FN(0x46a8e0, THISCALL, void *, sub_46a8e0_46a8e0, (char *self)) {
    CALL_THIS(0x4771a0, self + 4);
    CALL_THIS(0x46aa60, self);
    return self;
}
