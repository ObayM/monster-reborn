#include "../decomp.h"

/* disables IME handling once: sets state flag to 2 and calls WINNLSEnableIME(hwnd, FALSE) */
GAME_FN(0x547640, CDECLCALL, void, IME_Disable_547640, (void)) {
    if (GAME_VAR(int32_t, 0xa3ee04) != 2) {
        GAME_VAR(int32_t, 0xa3ee04) = 2;
        uint32_t h = CALL_CDECL(0x494020);
        CALL_STD(0x5c1ad0, h, 0);
    }
}
