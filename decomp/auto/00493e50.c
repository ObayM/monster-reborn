#include "../decomp.h"

/* posts WM_CLOSE to the window if flagged, then calls the base routine */
GAME_FN(0x493e50, THISCALL, uint32_t, sub_493e50, (char *self)) {
    if (FIELD(uint8_t, self, 0x83) != 0) {
        uint32_t hwnd = FIELD(uint32_t, self, 0x18);
        if (hwnd != 0) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da264), hwnd, 0x10, 0, 0);
        }
    }
    return CALL_THIS(0x565070, self);
}
