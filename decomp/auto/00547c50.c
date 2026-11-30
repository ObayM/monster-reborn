#include "../decomp.h"

/* destructor: set vtable, call helper, then base destructor-style call */
GAME_FN(0x547c50, THISCALL, void, sub_547c50, (uint32_t *self)) {
    *self = 0x5dc938;
    CALL_CDECL(0x547ce0);
    CALL_THIS(0x5477c0, self);
}
