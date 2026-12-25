#include "../decomp.h"

/* if the window is active and cursor is above the menu threshold with a menu present, redraw menu bar and set flag at 0x230 */
GAME_FN(0x4a8f00, THISCALL, void, Display_ShowMenuBar, (uint32_t self)) {
    int32_t pt[2];
    if ((CALL(Display_IsFullscreen, self) & 0xff) == 0) {
        FIELD(uint8_t, self, 0x230) = 0;
        return;
    }
    if (WIN32(GetActiveWindow) != FIELD(uint32_t, self, 0x1b4))
        return;
    WIN32(GetCursorPos, (uint32_t)pt);
    if (pt[1] >= FIELD(int32_t, self, 0x1b8))
        return;
    if (WIN32(GetMenu, FIELD(uint32_t, self, 0x1b4)) == 0)
        return;
    {
        uint32_t hwnd = FIELD(uint32_t, self, 0x1b4);
        uint32_t v = FIELD(uint32_t, self, 0x1b8);
        WIN32(DrawMenuBar, hwnd);
        if (v != 0)
            FIELD(uint8_t, self, 0x230) = 1;
    }
}
