#include "../decomp.h"

/* compares a window's title against a stored string; if it matches, activates the window and returns 0, else 1 */
GAME_FN(0x544750, THISCALL, uint32_t, WindowFinder_ActivateIfSameExe, (uint32_t *self, uint32_t hwnd)) {
    char buf[260];
    if (CALL(WindowFinder_GetExeName, self, hwnd, (uint32_t)buf, 0x104) == 0) {
        const char *s = (const char *)FIELD(uint32_t, self, 4);
        if (s == NULL) {
            s = (const char *)ADDR(String_Empty);
        }
        if (WIN32(lstrcmpA, (uint32_t)s, (uint32_t)buf) == 0) {
            WIN32(ShowWindow, hwnd, 1);
            WIN32(SetForegroundWindow, hwnd);
            return 0;
        }
    }
    return 1;
}
