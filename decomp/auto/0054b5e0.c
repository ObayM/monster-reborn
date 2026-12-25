#include "../decomp.h"

/* sets the hidden flag at +0x11; when it changes, tells the thread's window to show or hide the cursor */
GAME_FN(0x54b5e0, THISCALL, void, SoftCursor_SetHidden, (uint8_t *self, uint32_t value)) {
    uint8_t hidden = (uint8_t)value;
    if (self[0x11] != hidden) {
        self[0x11] = hidden;
        uint32_t show = (hidden == 0);
        uint32_t app = CALL_STD(AT_ThreadTable_GetApp, show);
        CALL(Window_HideCursor, app + 0x14, show);
    }
}
