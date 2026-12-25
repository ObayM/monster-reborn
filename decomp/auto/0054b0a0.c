#include "../types/mouse.h"

/* constructor: runs the base constructor, installs the vtable and zeroes the fields */
GAME_FN(0x54b0a0, THISCALL, uint32_t, MouseState_Construct, (MouseState *self)) {
    CALL(Mouse_Construct, self);
    self->mouse.vtbl = ADDR(MouseState_Vtable);
    self->right_now = 0;
    self->left_now = 0;
    self->buttons = 0;
    self->y = 0;
    self->x = 0;
    self->locked_for = 2;
    return (uint32_t)self;
}
