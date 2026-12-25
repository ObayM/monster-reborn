#include "../types/list_screen.h"

/* the panel is open or busy opening, switching or closing */
GAME_FN(0x448200, THISCALL, uint32_t, ListScreen_IsOpen, (ListScreen *self)) {
    return self->panel.state == PANEL_OPENING
        || self->panel.state == PANEL_SWITCHING
        || self->panel.state == PANEL_CLOSING;
}
