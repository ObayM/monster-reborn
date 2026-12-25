#include "../decomp.h"

/* destructor: set vtable, call helper, then base destructor-style call */
GAME_FN(0x547c50, THISCALL, uint32_t, sub_547c50, (uint32_t *self)) {
    *self = STR(0x5dc938, "`~T");
    CALL(Duel_CanViewAll);
    return CALL(SetVtable_5477c0, self);
}
