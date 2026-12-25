#include "../decomp.h"

/* destroys three subobjects of this object at offsets 0x7e0, 0x5cc and 0x0 */
GAME_FN(0x4486a0, THISCALL, uint32_t, sub_4486a0, (void *self)) {
    CALL(sub_547880, (void *)((char *)self + 0x7e0));
    CALL(sub_4a6680, (void *)((char *)self + 0x5cc));
    return CALL(sub_566300, self);
}
