#include "../decomp.h"

/* if the window is active and cursor is above the menu threshold with a menu present, redraw menu bar and set flag at 0x230 */
GAME_FN(0x4a8f00, THISCALL, void, sub_4a8f00_4a8f00, (uint32_t self)) {
    int32_t pt[2];
    if ((CALL_THIS(0x4a8d40, self) & 0xff) == 0) {
        FIELD(uint8_t, self, 0x230) = 0;
        return;
    }
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da24c)) != FIELD(uint32_t, self, 0x1b4))
        return;
    CALL_STD(GAME_VAR(uint32_t, 0x5da27c), (uint32_t)pt);
    if (pt[1] >= FIELD(int32_t, self, 0x1b8))
        return;
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da240), FIELD(uint32_t, self, 0x1b4)) == 0)
        return;
    {
        uint32_t hwnd = FIELD(uint32_t, self, 0x1b4);
        uint32_t v = FIELD(uint32_t, self, 0x1b8);
        CALL_STD(GAME_VAR(uint32_t, 0x5da248), hwnd);
        if (v != 0)
            FIELD(uint8_t, self, 0x230) = 1;
    }
}
