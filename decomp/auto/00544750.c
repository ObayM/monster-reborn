#include "../types/window_finder.h"

/* compares a window's title against the stored exe name; if it matches, activates the window and returns 0, else 1 */
GAME_FN(0x544750, THISCALL, uint32_t, WindowFinder_ActivateIfSameExe, (WindowFinder *self, uint32_t hwnd)) {
    char title[260];
    if (CALL(WindowFinder_GetExeName, self, hwnd, title, 260) == 0) {
        const char *exe_name = String_Text(&self->exe_name);
        if (WIN32(lstrcmpA, exe_name, title) == 0) {
            WIN32(ShowWindow, hwnd, 1);
            WIN32(SetForegroundWindow, hwnd);
            return 0;
        }
    }
    return 1;
}
