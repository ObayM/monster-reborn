#include "../decomp.h"

/* move a window to (x, y) via SetWindowPos if it has a handle and the flag byte is clear; returns true when the call failed */
GAME_FN(0x566c90, THISCALL, uint32_t, Window_SetPos_566c90, (uint8_t *self, int32_t x, int32_t y)) {
    uint32_t hwnd = FIELD(uint32_t, self, 8);
    if (hwnd != 0 && FIELD(uint8_t, self, 0xc) == 0) {
        uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da2f0), hwnd, 0, x, y, 0, 0, 5);
        return r == 0;
    }
    return 0;
}
