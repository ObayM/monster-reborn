#include "../decomp.h"

/* sets cursor visibility, forcing it hidden while the flag at 0x65 is set */
GAME_FN(0x566f00, THISCALL, void, Cursor_SetVisible, (uint8_t *self, uint32_t arg)) {
    uint8_t visible = (uint8_t)arg;
    if (self[0x65] != 0) {
        visible = 0;
    }
    if (self[0x64] != visible) {
        self[0x64] = visible;
        WIN32(ShowCursor, (uint32_t)visible);
    }
}
