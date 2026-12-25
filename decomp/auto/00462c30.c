#include "../types/panel.h"

/* advances the page (clamped to 2); while it is still below 1, builds the buttons and starts opening */
GAME_FN(0x462c30, THISCALL, uint32_t, SortPanel_NextPage, (SortPanel *self)) {
    int32_t page = self->panel.page + 1;
    if (page >= 2) {
        page = 2;
    }
    self->panel.page = page;

    if (page < 1) {
        uint32_t result = CALL(SortPanel_BuildButtons, self);
        self->panel.progress = 0;
        self->panel.state = PANEL_OPENING;
        return result;
    }
    return (uint32_t)page;
}
