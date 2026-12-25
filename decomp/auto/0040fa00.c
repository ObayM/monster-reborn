#include "../types/game_mouse.h"

/* destructor: this class adds nothing to MouseState, so it only sets its own vtable */
GAME_FN(0x40fa00, THISCALL, uint32_t, GameMouse_Destruct, (GameMouse *self)) {
    self->vtbl = ADDR(GameMouse_Vtable);
    return CALL(MouseState_Destruct, self);
}
