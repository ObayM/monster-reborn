#include "../decomp.h"

/* destructor: installs the vtable, releases DirectDraw, then tail-calls the base destructor */
GAME_FN(0x4a6010, THISCALL, uint32_t, DirectDraw_Destruct, (uint32_t *self)) {
    *self = ADDR(DirectDraw_Vtable);
    CALL(DirectDraw_Release, self);
    return CALL_THIS(AT_Com_ReleaseThread, self);
}
