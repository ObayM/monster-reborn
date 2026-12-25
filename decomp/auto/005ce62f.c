#include "../decomp.h"

/* lazily loads user32 message-box APIs and displays a message box on the active popup window */
GAME_FN(0x5ce62f, CDECLCALL, uint32_t, Crt_ShowMessageBox, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t hModule;
    uint32_t proc;
    uint32_t hwnd = 0;

    if (Win_MessageBox == 0) {
        hModule = WIN32(LoadLibraryA, STR(0x5dea18, "user32.dll"));
        if (hModule == 0) {
            return 0;
        }

        proc = WIN32(GetProcAddress, hModule, STR(0x5dea0c, "MessageBoxA"));
        Win_MessageBox = proc;
        if (proc == 0) {
            return 0;
        }

        Win_GetActiveWindow =
            WIN32(GetProcAddress, hModule, STR(0x5de9fc, "GetActiveWindow"));
        Win_GetLastActivePopup =
            WIN32(GetProcAddress, hModule, STR(0x5de9e8, "GetLastActivePopup"));
    }

    if (Win_GetActiveWindow != 0) {
        hwnd = CALL_STD(Win_GetActiveWindow);
        if (hwnd != 0 && Win_GetLastActivePopup != 0) {
            hwnd = CALL_STD(Win_GetLastActivePopup, hwnd);
        }
    }

    return CALL_STD(Win_MessageBox, hwnd, param_1, param_2, param_3);
}
