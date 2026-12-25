#include "../decomp.h"

/* lazily loads user32 message-box APIs and displays a message box on the active popup window */
GAME_FN(0x5ce62f, CDECLCALL, uint32_t, Crt_ShowMessageBox, (uint32_t text, uint32_t caption, uint32_t flags)) {
    if (Win_MessageBox == 0) {
        uint32_t module = WIN32(LoadLibraryA, STR(0x5dea18, "user32.dll"));
        if (module == 0) {
            return 0;
        }

        uint32_t proc = WIN32(GetProcAddress, module, STR(0x5dea0c, "MessageBoxA"));
        Win_MessageBox = proc;
        if (proc == 0) {
            return 0;
        }

        Win_GetActiveWindow =
            WIN32(GetProcAddress, module, STR(0x5de9fc, "GetActiveWindow"));
        Win_GetLastActivePopup =
            WIN32(GetProcAddress, module, STR(0x5de9e8, "GetLastActivePopup"));
    }

    uint32_t window = 0;
    if (Win_GetActiveWindow != 0) {
        window = CALL_STD(Win_GetActiveWindow);
        if (window != 0 && Win_GetLastActivePopup != 0) {
            window = CALL_STD(Win_GetLastActivePopup, window);
        }
    }

    return CALL_STD(Win_MessageBox, window, text, caption, flags);
}
