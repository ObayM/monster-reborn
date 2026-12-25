#include "../decomp.h"

/* sets cursor visibility state (forced hidden if flag at 0x65 is set) and calls ShowCursor on change */
GAME_FN(0x566f00, THISCALL, void, Cursor_SetVisible, (uint8_t *self, uint32_t arg)) {
    uint8_t v = (uint8_t)arg;
    if (self[0x65] != 0) {
        v = 0;
    }
    if (self[0x64] != v) {
        self[0x64] = v;
        WIN32(ShowCursor, (uint32_t)v);
    }
}
