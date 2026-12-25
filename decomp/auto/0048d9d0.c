#include "../decomp.h"

/* initializes two embedded containers and then a base subobject */
GAME_FN(0x48d9d0, THISCALL, uint32_t, sub_48d9d0, (uint32_t self)) {
    CALL(VectorDtorIterator_5c3c2d, self + 0x198, 0x10, 2, AT_RefStr_Release);
    CALL(VectorDtorIterator_5c3c2d, self + 0x10, 0xc4, 2, 0x484a40);
    return CALL(sub_45cfe0, self);
}
