#include "../decomp.h"

/* constructor: installs the vtable, initializes members, then tail-calls the base constructor */
GAME_FN(0x4a6010, THISCALL, uint32_t, DirectDraw_Destruct, (uint32_t *self)) {
    *self = ADDR(DirectDraw_Vtable);
    CALL(DirectDraw_Release, self);
    return CALL_THIS(AT_Com_ReleaseThread, self);
}
