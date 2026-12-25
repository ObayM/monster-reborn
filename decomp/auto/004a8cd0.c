#include "../types/display.h"

/* Keeps its settings and starts */
GAME_FN(0x4a8cd0, THISCALL, uint32_t, Display_SetMode,
    (Display *self, uint32_t fullscreen, uint32_t width, uint32_t height, uint32_t depth))
{
    if (width != 0) self->width = width;
    if (height != 0) self->height = height;
    self->depth = depth != 0 ? depth : 0x10;
    CALL(Display_ChangeMode, self, fullscreen);
    return 0;
}
