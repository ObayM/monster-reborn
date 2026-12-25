#include "../decomp.h"

/* Returns 0 once the program should stop. */
GAME_FN(0x493d50, THISCALL, uint8_t, WinApp_PumpMessages, (uint8_t *self)) {
    uint32_t msg[7];
    if (self[0x87] == 0) {
        while (WIN32(PeekMessageA, msg, 0, 0, 0, 1) != 0) {
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    } else {
        uint32_t r = WIN32(GetMessageA, msg, 0, 0, 0);
        if (r != 0 && r != 0xffffffffu) {
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    }
    CALL(PumpTasks_RunAll);
    if (self[0x85] != 0) {
        while (self[0x80] != 0) {
            uint32_t r = WIN32(GetMessageA, msg, 0, 0, 0);
            if (r == 0 || r == 0xffffffffu) break;
            WIN32(TranslateMessage, msg);
            WIN32(DispatchMessageA, msg);
        }
    }
    return self[9];
}
