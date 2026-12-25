#include "../decomp.h"

/* sets the object's vtable to the derived class and tail-calls the base destructor */
GAME_FN(0x4a6310, THISCALL, uint32_t, Destructor_4a6310, (uint32_t *self)) {
    self[0] = 0x5dc6a0;
    return CALL(ReleaseInterface_4a62c0, self);
}
