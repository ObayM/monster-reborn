#include "../decomp.h"

/* sets the object's vtable to the derived class and tail-calls the release/destructor */
GAME_FN(0x4a6310, THISCALL, uint32_t, Clipper_Destruct, (uint32_t *self)) {
    self[0] = ADDR(Clipper_Vtable);
    return CALL(Clipper_Release, self);
}
