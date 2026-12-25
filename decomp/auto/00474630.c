#include "../types/deck_windows.h"

/* counts up to 1; below that it also shows the first page (NoticeWindow_ShowButtons) and starts again */
GAME_FN(0x474630, THISCALL, int32_t, NoticeWindow_OnClosed, (NoticeWindow *self)) {
    int32_t page = self->panel.page + 1;
    if (page > 1) {
        page = 1;
    }
    self->panel.page = page;
    if (page < 1) {
        CALL(NoticeWindow_ShowButtons, self);
        self->panel.state = PANEL_OPENING;
        self->panel.progress = 0;
        page = 0;
    }
    self->panel.base.active = 0;
    return page;
}
