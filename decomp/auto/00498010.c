#include "../types/canvas.h"
#include "../pixels.h"

/* Uses alpha if the source has it, else the key color. */
GAME_FN(0x498010, THISCALL, uint32_t, Canvas_DrawAuto,
        (Canvas *self, CanvasRef *source, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    /* the source's own has-alpha check, its vtable's SURFACE slot is not in the headers */
    uint32_t has_alpha = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, source, 0), 0x40), source);

    if ((has_alpha & 0xff) == 0) {
        return VCALL(self, CANVAS_DRAW_KEYED, source, arg2, arg3, arg4, arg5, arg6);
    }
    return VCALL(self, CANVAS_DRAW_ALPHA, source, arg2, arg3, arg4, arg5, arg6);
}
