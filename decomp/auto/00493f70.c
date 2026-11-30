#include "../decomp.h"

/* sets the object's vtable pointer to 0x5dc0e0, then calls a base/cleanup function with the object */
GAME_FN(0x493f70, THISCALL, void, sub_493f70, (uint32_t *self)) {
    *self = 0x5dc0e0;
    CALL_CDECL(0x4945d0, self);
}
