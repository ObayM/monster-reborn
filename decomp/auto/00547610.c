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
