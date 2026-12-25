#include "../decomp.h"

/* sets vtable to DirectSound_Vtable, runs two cleanup calls, then calls WindowHandlers_RemoveForCurrentThread(this); returns its result */
GAME_FN(0x4a6ac0, THISCALL, uint32_t, DirectSound_Destruct, (uint32_t *self)) {
    *self = ADDR(DirectSound_Vtable);
    CALL(DirectSound_Release, self);
    CALL(Com_ReleaseThread);
    return CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)self);
}
