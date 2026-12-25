#include "../decomp.h"

/* destructor: sets the vtable, destroys the member at +0xc, then calls the base destructor */
GAME_FN(0x45b380, THISCALL, uint32_t, TextImage_Destruct, (uint32_t *self)) {
    self[0] = ADDR(TextImage_Vtable);
    CALL(Font_Destruct, self + 3);
    return CALL(CanvasRef_Destruct, self);
}
