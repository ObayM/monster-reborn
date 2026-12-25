#include "../decomp.h"

/* moves the cursor to (x, y), offsetting by the window's client origin unless the check function says otherwise */
GAME_FN(0x54aef0, STDCALL, uint32_t, Mouse_SetCursorPos, (int32_t x, int32_t y)) {
    int32_t pt[2];
    pt[0] = 0;
    pt[1] = 0;
    if ((uint8_t)CALL(Window_GetFullscreen) != 0) {
        WIN32(SetCursorPos, x, y);
        return 0;
    }
    {
        uint32_t hwnd = CALL(WinApp_GetCurrentWindow);
        WIN32(ClientToScreen, hwnd, (uint32_t)pt);
    }
    WIN32(SetCursorPos, x + pt[0], pt[1] + y);
    return 0;
}
