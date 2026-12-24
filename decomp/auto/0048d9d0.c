#include "../decomp.h"

/* initializes two embedded containers and then a base subobject */
GAME_FN(0x48d9d0, THISCALL, uint32_t, sub_48d9d0_48d9d0, (uint32_t self)) {
    CALL_STD(0x5c3c2d, self + 0x198, 0x10, 2, 0x55dc70);
    CALL_STD(0x5c3c2d, self + 0x10, 0xc4, 2, 0x484a40);
    return CALL_THIS(0x45cfe0, self);
}
