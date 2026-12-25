#include "../decomp.h"

/* window-procedure wrapper: handles WM_NCACTIVATE and WM_MOUSEWHEEL, forwards all other messages */
GAME_FN(0x47fbf0, THISCALL, uint32_t, Mouse_OnMessage_47fbf0,
        (uint8_t *self, uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam))
{
    if (msg == 0x86) {
        if (wparam != 0) {
            CALL(sub_544b40, self, 2);
        }
        return 0;
    }
    if (msg == 0x20a) {
        int16_t delta = (int16_t)(uint16_t)(wparam >> 16);
        uint32_t cur = FIELD(uint32_t, self, 0x2c);
        FIELD(uint32_t, self, 0x2c) = cur + (delta > 0 ? 1u : (uint32_t)-1);
        return 0;
    }
    return CALL(Mouse_OnMessage_54b030, self, hwnd, msg, wparam, lparam);
}
