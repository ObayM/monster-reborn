#include "../types/win_app.h"

/* Returns 0 once the program should stop. */
GAME_FN(0x493d50, THISCALL, uint8_t, WinApp_PumpMessages, (WinApp *self)) {
    uint32_t msg[7];
    if (self->blocking == 0) {
        while (WIN32(PeekMessageA, msg, 0, 0, 0, 1) != 0) {
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    } else {
        uint32_t result = WIN32(GetMessageA, msg, 0, 0, 0);
        if (result != 0 && result != 0xffffffffu) {
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    }
    CALL(PumpTasks_RunAll);
    if (self->wait_while_busy != 0) {
        while (self->busy != 0) {
            uint32_t result = WIN32(GetMessageA, msg, 0, 0, 0);
            if (result == 0 || result == 0xffffffffu) break;
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    }
    return self->running;
}
