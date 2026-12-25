#include "../decomp.h"

/* moves the window to (x, y) if it has a handle and the flag byte is clear; true when SetWindowPos failed */
GAME_FN(0x566c90, THISCALL, uint32_t, Window_SetPos, (uint8_t *self, int32_t x, int32_t y)) {
    uint32_t hwnd = FIELD(uint32_t, self, 8);
    if (hwnd != 0 && FIELD(uint8_t, self, 0xc) == 0) {
        uint32_t ok = WIN32(SetWindowPos, hwnd, 0, x, y, 0, 0, 5);
        return ok == 0;
    }
    return 0;
}
