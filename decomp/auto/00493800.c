#include "../types/win_app.h"

/* pumps messages and dispatches whatever the thread sub-object handles while messages remain */
GAME_FN(0x493800, THISCALL, void, WinApp_MainLoop, (WinApp *self)) {
    while ((uint8_t)CALL(WinApp_PumpMessages, self) != 0) {
        uint32_t *vtbl = (uint32_t *)self->thread_vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, 0x1c), &self->thread_vtbl, 0x14);
    }
}
