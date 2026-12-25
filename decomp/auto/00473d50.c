#include "../types/deck_windows.h"

/* counts the page up to at most 1; while it is still below 1, the window opens again without its buttons */
GAME_FN(0x473d50, THISCALL, void, QuestionWindow_OnClosed, (QuestionWindow *self))
{
    int32_t page = self->panel.page + 1;
    if (page >= 1)
        page = 1;
    self->panel.page = page;
    if (page < 1) {
        CALL(QuestionWindow_ShowButtons, self, 0);
        self->panel.progress = 0;
        self->panel.state = PANEL_OPENING;
    }
    self->panel.base.active = 0;
}
