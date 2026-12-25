#include "../decomp.h"

/* lazily loads user32 message-box APIs and displays a message box on the active popup window */
GAME_FN(0x5ce62f, CDECLCALL, uint32_t, ShowMessageBox_5ce62f, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t hModule;
    uint32_t proc;
    uint32_t hwnd = 0;

    if (GAME_VAR(uint32_t, 0xa53c80) == 0) {
        hModule = WIN32(LoadLibraryA, STR(0x5dea18, "user32.dll"));
        if (hModule == 0) {
            return 0;
        }

        proc = WIN32(GetProcAddress, hModule, STR(0x5dea0c, "MessageBoxA"));
        GAME_VAR(uint32_t, 0xa53c80) = proc;
        if (proc == 0) {
            return 0;
        }

        GAME_VAR(uint32_t, 0xa53c84) =
            WIN32(GetProcAddress, hModule, STR(0x5de9fc, "GetActiveWindow"));
        GAME_VAR(uint32_t, 0xa53c88) =
            WIN32(GetProcAddress, hModule, STR(0x5de9e8, "GetLastActivePopup"));
    }

    if (GAME_VAR(uint32_t, 0xa53c84) != 0) {
        hwnd = CALL_STD(GAME_VAR(uint32_t, 0xa53c84));
        if (hwnd != 0 && GAME_VAR(uint32_t, 0xa53c88) != 0) {
            hwnd = CALL_STD(GAME_VAR(uint32_t, 0xa53c88), hwnd);
        }
    }

    return CALL_STD(GAME_VAR(uint32_t, 0xa53c80), hwnd, param_1, param_2, param_3);
}
