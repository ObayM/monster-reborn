#include "../decomp.h"

/* posts WM_CLOSE to the window if flagged, then calls the base routine */
GAME_FN(0x493e50, THISCALL, uint32_t, WinApp_AskToStop, (char *self)) {
    if (FIELD(uint8_t, self, 0x83) != 0) {
        uint32_t hwnd = FIELD(uint32_t, self, 0x18);
        if (hwnd != 0) {
            WIN32(PostMessageA, hwnd, 0x10, 0, 0);
        }
    }
    return CALL(Thread_AskToStop, self);
}
