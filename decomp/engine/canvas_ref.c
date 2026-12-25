/* Canvas holder and drawable base class */
#include "../types/canvas.h"
#include "../pixels.h"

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

/* sets the object's vtable pointer */
GAME_FN(0x4968e0, THISCALL, void, Drawable_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(Drawable_Vtable);
}

/* always 0 */
GAME_FN(0x4968f0, THISCALL, uint32_t, Drawable_ReturnZero, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f))
{
    return 0;
}

/* stub returning 1, pops 3 stack arguments */
GAME_FN(0x496900, STDCALL, uint32_t, Drawable_ReturnOne, (uint32_t a, uint32_t b, uint32_t c)) {
    (void)a; (void)b; (void)c;
    return 1;
}

/* 0xff if the point is inside its size. */
GAME_FN(0x496910, THISCALL, uint32_t, Drawable_ContainsPoint, (void *self, int32_t x, int32_t y)) {
    uint8_t *slot0 = (uint8_t *)guest_frame() + 0x0; /* [esp] after prologue: first out param */
    uint8_t *slot1 = (uint8_t *)guest_frame() + 0x4; /* [esp+4]: second out param */

    /* the original passes pointers to its own stack slots, which the callee writes */
    VCALL(self, 0x38, slot0, slot1);

    if (x < 0 || x >= *(int32_t *)slot0)
        return 0;
    if (y < 0 || y >= *(int32_t *)slot1)
        return 0;
    return 0xff;
}

/* sets the object's vtable, optionally frees this object, and returns it */
GAME_FN(0x496960, THISCALL, uint32_t *, Drawable_Delete, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(Drawable_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* the has_alpha byte of the canvas */
GAME_FN(0x496980, THISCALL, uint8_t, Canvas_HasAlpha, (Canvas *self)) {
    return self->has_alpha;
}

/* returns the address of the canvas's has_alpha byte */
GAME_FN(0x496990, THISCALL, uint32_t, Canvas_GetAlphaFlag, (Canvas *self)) {
    return (uint32_t)&self->has_alpha;
}

GAME_DELETE(0x4969a0, CanvasRef_Delete, CanvasRef_Destruct)

/* scalar deleting destructor */
GAME_FN(0x4969c0, THISCALL, void *, Canvas_DeleteDerived, (void *self, uint32_t flags)) {
    CALL_THIS(0x4969e0, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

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
