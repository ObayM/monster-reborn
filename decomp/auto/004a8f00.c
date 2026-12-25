#include "../types/display.h"

/* redraws the menu bar while the cursor rests on it in a windowed game */
GAME_FN(0x4a8f00, THISCALL, void, Display_ShowMenuBar, (Display *self)) {
    int32_t cursor[2];
    if ((uint8_t)CALL(Display_IsFullscreen, self) == 0) {
        self->menu_shown = 0;
        return;
    }
    if (WIN32(GetActiveWindow) != self->window)
        return;
    WIN32(GetCursorPos, cursor);
    if (cursor[1] >= self->menu_height)
        return;
    if (WIN32(GetMenu, self->window) == 0)
        return;
    uint32_t height = self->menu_height;
    WIN32(DrawMenuBar, self->window);
    if (height != 0)
        self->menu_shown = 1;
}
