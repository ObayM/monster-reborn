#include "../decomp.h"

/* Gets the mouse cursor position relative to the client area; clears two flag bytes if it is outside it */
GAME_FN(0x54ae20, THISCALL, uint32_t, Mouse_GetClientPos, (uint8_t *self, int32_t *outX, int32_t *outY)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile int32_t *cursor = (volatile int32_t *)(frame + 0x0c);   /* POINT */
    volatile int32_t *origin = (volatile int32_t *)(frame + 0x14);   /* POINT */
    volatile int32_t *rect = (volatile int32_t *)(frame + 0x1c);     /* RECT */
    volatile int32_t *voutX = (volatile int32_t *)outX;
    volatile int32_t *voutY = (volatile int32_t *)outY;
    volatile uint8_t *vself = (volatile uint8_t *)self;
    uint32_t hwnd;

    origin[0] = 0;
    origin[1] = 0;
    WIN32(GetCursorPos, (uint32_t)(void *)cursor);
    if ((CALL(Window_GetFullscreen) & 0xff) != 0) {
        *voutX = cursor[0];
        *voutY = cursor[1];
        return 0;
    }
    hwnd = CALL(WinApp_GetCurrentWindow);
    WIN32(ClientToScreen, hwnd, (uint32_t)(void *)origin);
    *voutX = cursor[0] - origin[0];
    *voutY = cursor[1] - origin[1];
    if (vself[8] == 0) {
        WIN32(ScreenToClient, hwnd, (uint32_t)(void *)cursor);
        WIN32(GetClientRect, hwnd, (uint32_t)(void *)rect);
        if (cursor[0] < 0 || rect[2] <= cursor[0] || cursor[1] < 0 || rect[3] <= cursor[1]) {
            vself[5] = 0;
            vself[4] = 0;
        }
    }
    return 0;
}
