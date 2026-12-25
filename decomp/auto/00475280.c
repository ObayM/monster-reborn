#include "../types/deck_windows.h"

/* draws the window, then its buttons while it is open */
GAME_FN(0x475280, THISCALL, void, WarningWindow_Draw, (WarningWindow *self, void *target)) {
    const uint32_t *counts = (const uint32_t *)ADDR(WarningWindow_ButtonCounts);

    CALL(Panel_DrawWindow, self, target, &self->text);
    if (self->panel.state != PANEL_OPEN) return;
    if ((int32_t)counts[self->panel.page] <= 0) return;

    Button *button = &self->ok;
    for (int32_t i = 0; i < (int32_t)counts[self->panel.page]; i++) {
        VCALL(button, BUTTON_DRAW, target);
        button++;
    }
}
