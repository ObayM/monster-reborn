#include "../decomp.h"

/* destructor: sets the class vtable, destroys the member at +0xc, then calls the base destructor */
GAME_FN(0x45b380, THISCALL, void, sub_45b380, (uint32_t *self)) {
    self[0] = 0x5db48c;
    CALL_THIS(0x544a40, (uint32_t *)((uint8_t *)self + 0xc));
    CALL_THIS(0x4969f0, self);
}
