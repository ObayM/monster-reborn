#include "../types/win_app.h"

/* HWND of this thread's program, 0 if there is none. */
GAME_FN(0x494020, CDECLCALL, uint32_t, WinApp_GetCurrentWindow, (void)) {
    WinApp *app = (WinApp *)CALL(ThreadTable_GetApp);
    if (!app) {
        return 0;
    }
    return app->hwnd;
}
