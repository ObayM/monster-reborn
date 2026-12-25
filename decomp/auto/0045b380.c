#include "../types/canvas.h"
#include "../types/font.h"

/* Destructor: sets the vtable, destroys the font member, then calls the base destructor. */
GAME_FN(0x45b380, THISCALL, uint32_t, TextImage_Destruct, (CanvasRef *self)) {
    self->vtbl = ADDR(TextImage_Vtable);
    CALL(Font_Destruct, &FIELD(Font, self, 0xc));
    return CALL(CanvasRef_Destruct, self);
}
