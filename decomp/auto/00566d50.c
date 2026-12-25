#include "../decomp.h"

/* Switches the window between fullscreen and windowed style when the global mode flag changed (or the dirty flag at +0x67 is set) */
GAME_FN(0x566d50, THISCALL, void, Window_UpdateMode, (uint8_t *self)) {
    uint8_t mode = GAME_VAR(uint8_t, 0xa5374c);
    if (FIELD(uint8_t, self, 0xc) != mode || FIELD(uint8_t, self, 0x67) != 0) {
        FIELD(uint8_t, self, 0xc) = mode;
        FIELD(uint8_t, self, 0x67) = 0;
        if (mode == 0) {
            int32_t w, h;
            int32_t rect[4];
            int32_t x, y;
            int32_t cw = FIELD(int32_t, self, 0x30);
            int32_t ch = FIELD(int32_t, self, 0x34);
            CALL(GetScreenResolution_566c70, &w, &h);
            x = (w - cw) >> 1;
            y = (h - ch) >> 1;
            rect[2] = cw + x;
            rect[0] = x;
            rect[3] = ch + y;
            rect[1] = y;
            CALL(Window_AdjustRect, self, rect, self + 0x10);
            CALL_STD(GAME_VAR(uint32_t, 0x5da2f0), FIELD(uint32_t, self, 8), 0, x, y,
                     rect[2] - rect[0], rect[3] - rect[1], 4);
            CALL_STD(GAME_VAR(uint32_t, 0x5da2e8), FIELD(uint32_t, self, 8), 0xfffffff0, FIELD(uint32_t, self, 0x38));
            {
                uint32_t m = CALL_STD(GAME_VAR(uint32_t, 0x5da240), FIELD(uint32_t, self, 8));
                CALL_STD(GAME_VAR(uint32_t, 0x5da2cc), FIELD(uint32_t, self, 8), m);
            }
            CALL_STD(GAME_VAR(uint32_t, 0x5da308), FIELD(uint32_t, self, 8), 5);
            CALL(Input_InitIME);
            return;
        }
        CALL_STD(GAME_VAR(uint32_t, 0x5da2e8), FIELD(uint32_t, self, 8), 0xfffffff0, 0x80000000);
        {
            uint32_t m = CALL_STD(GAME_VAR(uint32_t, 0x5da240), FIELD(uint32_t, self, 8));
            CALL_STD(GAME_VAR(uint32_t, 0x5da2cc), FIELD(uint32_t, self, 8), m);
        }
        CALL_STD(GAME_VAR(uint32_t, 0x5da308), FIELD(uint32_t, self, 8), 5);
        CALL(IME_Disable);
    }
}
