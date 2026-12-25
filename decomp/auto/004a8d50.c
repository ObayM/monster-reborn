#include "../types/display.h"

/* asks the primary surface's DirectDraw object to restore itself, then puts the screen mode back */
GAME_FN(0x4a8d50, THISCALL, uint32_t, Display_RestoreIfLost, (Display *self))
{
    uint32_t ddraw = CALL(Surface_GetDirectDraw, &self->primary);
    if (ddraw == 0)
        return 0;
    uint32_t vtbl = FIELD(uint32_t, (void *)ddraw, 0);
    uint32_t restore = FIELD(uint32_t, (void *)vtbl, 0x60);
    if (CALL_THIS(restore, vtbl, ddraw) == 0)
        return 0;
    return CALL(Display_ChangeMode, self, self->fullscreen);
}
