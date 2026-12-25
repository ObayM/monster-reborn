#include "../types/win_app.h"

/* marks the window as closing and sends it WM_CLOSE */
GAME_FN(0x493ee0, THISCALL, uint32_t, WinApp_Close, (WinApp *self)) {
    self->closing = 1;
    return WIN32(SendMessageA, self->hwnd, 0x10, 0, 0);
}
