#include "../decomp.h"

/* constructor: installs the vtable, initializes members, then tail-calls the base constructor */
GAME_FN(0x4a6010, THISCALL, uint32_t, sub_4a6010, (uint32_t *self)) {
    *self = 0x5dc69c;
    CALL(Release_4a6080, self);
    return CALL_THIS(AT_ComThread_Release, self);
}
