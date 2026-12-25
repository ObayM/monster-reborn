#include "../types/mouse.h"

/* destructor: sets the vtable back to the most derived one, then cleans up the base */
GAME_FN(0x54b0f0, THISCALL, uint32_t, MouseState_Destruct, (MouseState *self)) {
    self->mouse.vtbl = ADDR(MouseState_Vtable);
    return CALL(Mouse_Destruct, self);
}
