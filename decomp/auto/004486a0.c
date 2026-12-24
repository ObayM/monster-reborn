#include "../decomp.h"

/* destroys three subobjects of this object at offsets 0x7e0, 0x5cc and 0x0 */
GAME_FN(0x4486a0, THISCALL, uint32_t, sub_4486a0_4486a0, (void *self)) {
    CALL_THIS(0x547880, (void *)((char *)self + 0x7e0));
    CALL_THIS(0x4a6680, (void *)((char *)self + 0x5cc));
    return CALL_THIS(0x566300, self);
}
