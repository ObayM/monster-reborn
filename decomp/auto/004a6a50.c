#include "../types/direct_input.h"

/* constructor: sets the vtable and defaults, inits COM for this thread and registers as a window handler */
GAME_FN(0x4a6a50, THISCALL, uint32_t, DirectSound_Construct, (DirectSound *self)) {
    self->vtbl = ADDR(DirectSound_Vtable);
    self->com = 0;
    self->primary = 0;
    self->com_ready = (uint8_t)(CALL(Com_InitThread) == 0);
    self->format_flags = 7;
    uint32_t error = CALL(DirectSound_Init, self);
    DirectSound_InitError = error;
    if (error == 0) {
        CALL(WindowHandlers_AddForCurrentThread, self);
    }
    return (uint32_t)self;
}
