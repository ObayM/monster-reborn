#include "../types/canvas.h"

/* releases the canvas if the reference owns it, then turns the object back into a plain drawable */
GAME_FN(0x4969f0, THISCALL, uint8_t, CanvasRef_Destruct, (CanvasRef *self)) {
    self->vtbl = ADDR(CanvasRef_Vtable);
    uint8_t owns = self->owns;
    self->owns = 0;
    if (owns == 0) {
        self->canvas = NULL;
    } else {
        Canvas *canvas = self->canvas;
        self->canvas = NULL;
        if (canvas != NULL) {
            VCALL(canvas, CANVAS_DELETE, 1);
        }
        if (self->owns != 0 && self->canvas != NULL) {
            VCALL(self->canvas, CANVAS_DELETE, 1);
        }
    }
    self->vtbl = ADDR(Drawable_Vtable);
    return 0;
}
