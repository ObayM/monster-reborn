#include "../decomp.h"

/* moves the cursor to (x, y), offsetting by the window's client origin unless the check function says otherwise */
GAME_FN(0x54aef0, STDCALL, uint32_t, Cursor_SetPos_54aef0, (int32_t x, int32_t y)) {
    int32_t pt[2];
    pt[0] = 0;
    pt[1] = 0;
    if ((uint8_t)CALL_CDECL(0x494030) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da2f8), x, y);
        return 0;
    }
    {
        uint32_t hwnd = CALL_CDECL(0x494020);
        CALL_STD(GAME_VAR(uint32_t, 0x5da28c), hwnd, (uint32_t)pt);
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da2f8), x + pt[0], pt[1] + y);
    return 0;
}
