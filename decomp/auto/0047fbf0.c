#include "../types/game_mouse.h"

/* window-procedure wrapper: handles WM_NCACTIVATE and WM_MOUSEWHEEL, forwards all other messages */
GAME_FN(0x47fbf0, THISCALL, uint32_t, GameMouse_OnMessage,
        (GameMouse *self, uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam))
{
    if (msg == 0x86) {
        if (wparam != 0) {
            CALL(Font_SetShadowColor, self, 2);
        }
        return 0;
    }
    if (msg == 0x20a) {
        int16_t delta = (int16_t)(uint16_t)(wparam >> 16);
        self->next_wheel += delta > 0 ? 1 : -1;
        return 0;
    }
    return CALL(Mouse_TrackButtons, self, hwnd, msg, wparam, lparam);
}
