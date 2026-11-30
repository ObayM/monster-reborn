#include "../decomp.h"

/* sets the object's vtable to the derived class and tail-calls the base destructor */
GAME_FN(0x4a6310, THISCALL, void, Destructor_4a6310, (uint32_t *self)) {
    self[0] = 0x5dc6a0;
    CALL_THIS(0x4a62c0, self);
}
