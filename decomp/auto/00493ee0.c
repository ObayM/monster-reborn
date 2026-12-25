#include "../decomp.h"

/* marks the window as closing/closed and posts WM_SETTEXT-style message 0x10 to its hwnd */
GAME_FN(0x493ee0, THISCALL, uint32_t, WinApp_Close, (uint8_t *self)) {
    self[0x86] = 1;
    return WIN32(SendMessageA,
                    FIELD(uint32_t, self, 0x1c), 0x10, 0, 0);
}
