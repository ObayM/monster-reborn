#include "../types/display.h"

/* 0 when the window has no menu. */
GAME_FN(0x4a89f0, THISCALL, uint32_t, Display_GetMenuHeight, (Display *self)) {
    uint32_t menu = WIN32(GetMenu, self->window);
    if (menu != 0) {
        return self->menu_height;
    }
    return 0;
}
