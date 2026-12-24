#include "../decomp.h"

/* marks the window as closing/closed and posts WM_SETTEXT-style message 0x10 to its hwnd */
GAME_FN(0x493ee0, THISCALL, uint32_t, sub_493EE0, (uint8_t *self)) {
    self[0x86] = 1;
    return CALL_STD(GAME_VAR(uint32_t, 0x5da250),
                    FIELD(uint32_t, self, 0x1c), 0x10, 0, 0);
}
