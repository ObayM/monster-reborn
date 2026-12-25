#include "../types/canvas.h"

/* constructor: creates the canvas object it will hold (type chosen by Processor_GetLevel) and owns it */
static void CanvasRef_ReplaceCanvas(CanvasRef *self, uint32_t vtable)
{
    Canvas *canvas = (Canvas *)CALL(Mem_Alloc, 0xb0);
    if (canvas) {
        CALL(Canvas_Construct, canvas);
        canvas->vtbl = vtable;
    }
    uint8_t old_owns = self->owns;
    self->owns = 0;
    if (old_owns == 0) {
        self->canvas = NULL;
    } else {
        Canvas *old_canvas = self->canvas;
        self->canvas = NULL;
        if (old_canvas) {
            VCALL(old_canvas, CANVAS_DELETE, 1);
        }
    }
    if (canvas) {
        self->canvas = canvas;
        self->owns = 1;
    }
}

/* Makes the canvas class that fits the processor. */
GAME_FN(0x496760, THISCALL, CanvasRef *, CanvasRef_Construct, (CanvasRef *self)) {
    self->owns = 0;
    self->canvas = NULL;
    self->vtbl = ADDR(CanvasRef_Vtable);
    switch (CALL(Processor_GetLevel)) {
    case 1:
    case 2:
        CanvasRef_ReplaceCanvas(self, ADDR(Canvas_VtablePlain));
        break;
    case 3:
        CanvasRef_ReplaceCanvas(self, ADDR(Canvas_VtableLevel3));
        break;
    case 4:
        CanvasRef_ReplaceCanvas(self, ADDR(Canvas_VtableLevel4));
        break;
    }
    return self;
}
