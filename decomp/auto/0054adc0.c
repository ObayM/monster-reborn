#include "../types/mouse.h"

/* constructor: sets vtable, clears the button flags, registers with the window handlers */
GAME_FN(0x54adc0, THISCALL, uint32_t, Mouse_Construct, (Mouse *self)) {
    self->vtbl = ADDR(Mouse_Vtable);
    self->no_clip = 0;
    self->right = 0;
    self->left = 0;
    self->old_right = 0;
    self->old_left = 0;
    CALL(WindowHandlers_AddForCurrentThread, (uint32_t)self);
    return (uint32_t)self;
}
