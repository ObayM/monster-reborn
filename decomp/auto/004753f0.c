#include "../types/deck_windows.h"

/* clamps a counter to 1 and, while it stays below, readies the window to open again */
GAME_FN(0x4753f0, THISCALL, int32_t, WarningWindow_OnClosed, (WarningWindow *self)) {
    int32_t page = self->panel.page + 1;
    if (page >= 1) {
        page = 1;
    }
    self->panel.page = page;
    if (page < 1) {
        self->panel.state = PANEL_OPENING;
        self->panel.progress = 0;
        self->panel.base.active = 0;
        return 0;
    }
    self->panel.base.active = 0;
    return page;
}
