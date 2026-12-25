#include "../decomp.h"

/* disables IME handling once: sets state flag to 2 and calls WINNLSEnableIME(hwnd, FALSE) */
GAME_FN(0x547640, CDECLCALL, void, IME_Disable, (void)) {
    if (Input_ImeState != 2) {
        Input_ImeState = 2;
        uint32_t window = CALL(WinApp_GetCurrentWindow);
        CALL_STD(0x5c1ad0, window, 0);
    }
}
