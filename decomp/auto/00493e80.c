#include "../types/win_app.h"

/* window procedure: handles WM_DESTROY and WM_CLOSE */
GAME_FN(0x493e80, THISCALL, uint32_t, WinApp_WndProc,
        (WinApp *self, uint32_t hwnd, uint32_t msg, uint32_t wParam, uint32_t lParam)) {
    if (msg == 2) {
        if (self == WinApp_Main) {
            WIN32(PostQuitMessage, 0);
        }
    } else if (msg == 0x10) {
        if (!self->closing) {
            if (VCALL(self, 0x20) != 0) {
                return 1;
            }
        }
        VCALL(&self->thread_vtbl, 0x18);
        return 1;
    }
    return 0;
}
