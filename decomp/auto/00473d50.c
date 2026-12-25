#include "../decomp.h"

/* increments a counter at +0xbc (clamped to 1); if still below 1, resets the state and sets flags, then clears byte at +4 */
GAME_FN(0x473d50, THISCALL, void, QuestionWindow_OnClosed, (uint32_t self)) {
    int32_t v = FIELD(int32_t, self, 0xbc) + 1;
    if (v >= 1) {
        v = 1;
    }
    FIELD(int32_t, self, 0xbc) = v;
    if (v < 1) {
        CALL(QuestionWindow_ShowButtons, self, 0);
        FIELD(uint32_t, self, 0xc0) = 0;
        FIELD(uint32_t, self, 0xc4) = 1;
    }
    FIELD(uint8_t, self, 4) = 0;
}
