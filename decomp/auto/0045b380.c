#include "../decomp.h"

/* destructor: sets the vtable, destroys the member at +0xc, then calls the base destructor */
GAME_FN(0x45b380, THISCALL, uint32_t, sub_45b380, (uint32_t *self)) {
    self[0] = 0x5db48c;
    CALL(StrPair_Destroy, self + 3);
    return CALL(sub_4969f0, self);
}
