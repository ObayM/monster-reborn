#include "../decomp.h"

/* maps a slot index to a screen position, or dispatches special indices (-3, -2, <0, 0x32, 0x33) to the 0x47e0f0 handler */
GAME_FN(0x47e1a0, THISCALL, void, sub_47e1a0, (uint32_t self, int32_t idx)) {
    char flag = FIELD(char, self, 0x43d);
    if (flag != 0 && idx == -3) {
        CALL_THIS(0x47e0f0, self, 0xd);
        return;
    }
    if (flag != 0 && idx == -2) {
        CALL_THIS(0x47e0f0, self, 0x10);
        return;
    }
    if (idx < 0) {
        CALL_THIS(0x47e0f0, self, 1);
        return;
    }
    if (idx < 0x32) {
        int32_t w = GAME_VAR(int32_t, 0x5f3004);
        int32_t h = GAME_VAR(int32_t, 0x5f3008);
        int32_t x = (idx % 10) * 0x37 + FIELD(int32_t, self, 0x41c) + w / 2;
        int32_t y = (idx / 10) * 0x57 + FIELD(int32_t, self, 0x420) + h / 2;
        CALL_THIS(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), x, y);
        return;
    }
    if (idx == 0x32) {
        CALL_THIS(0x47e0f0, self, 5);
        return;
    }
    if (idx == 0x33) {
        CALL_THIS(0x47e0f0, self, 7);
    }
}
