/* Switching the input method editor */
#include "../decomp.h"

/* Turns the input method editor on. */
GAME_FN(0x547610, CDECLCALL, uint32_t, Input_InitIME, (void)) {
    if (Input_ImeState != 1) {
        Input_ImeState = 1;
        uint32_t window = CALL(WinApp_GetCurrentWindow, 1);
        return CALL_STD(0x5c1ad0, window, 1);
    }
    return 1;
}

/* disables IME handling once: sets state flag to 2 and calls WINNLSEnableIME(hwnd, FALSE) */
GAME_FN(0x547640, CDECLCALL, void, IME_Disable, (void)) {
    if (Input_ImeState != 2) {
        Input_ImeState = 2;
        uint32_t window = CALL(WinApp_GetCurrentWindow);
        CALL_STD(0x5c1ad0, window, 0);
    }
}

GAME_EMPTY_INIT(0x547670, Ime_StaticInit1)
