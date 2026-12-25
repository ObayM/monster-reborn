#include "../types/direct_input.h"

/* destructor: back to the base vtable, releases COM and this thread, unregisters the window handler */
GAME_FN(0x4a6ac0, THISCALL, uint32_t, DirectSound_Destruct, (DirectSound *self)) {
    self->vtbl = ADDR(DirectSound_Vtable);
    CALL(DirectSound_Release, self);
    CALL(Com_ReleaseThread);
    return CALL(WindowHandlers_RemoveForCurrentThread, self);
}
