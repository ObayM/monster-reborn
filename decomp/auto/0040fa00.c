#include "../decomp.h"

GAME_FN(0x40fa00, THISCALL, uint32_t, GameMouse_Destruct, (uint32_t *self)) {
    *self = ADDR(GameMouse_Vtable);
    return CALL(MouseState_Destruct, self);
}
