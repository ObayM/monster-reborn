#include "../types/list_screen.h"

/* draws the panel into target unless page 1 is set */
GAME_FN(0x472fe0, THISCALL, void, ListScreen_Draw, (ListScreen *self, uint8_t *target)) {
    if (self->panel.page != 1) {
        CALL(Panel_DrawWindow, self, target, &self->sheet);
    }
}
