#include "../decomp.h"

/* Switches the window between fullscreen and windowed style when the global mode flag changed (or the dirty flag at +0x67 is set) */
GAME_FN(0x566d50, THISCALL, void, Window_UpdateMode, (uint8_t *self)) {
    uint8_t fullscreen = Window_Fullscreen;
    if (FIELD(uint8_t, self, 0xc) != fullscreen || FIELD(uint8_t, self, 0x67) != 0) {
        FIELD(uint8_t, self, 0xc) = fullscreen;
        FIELD(uint8_t, self, 0x67) = 0;
        if (fullscreen == 0) {
            int32_t screen_width, screen_height;
            int32_t rect[4];
            int32_t left, top;
            int32_t client_width = FIELD(int32_t, self, 0x30);
            int32_t client_height = FIELD(int32_t, self, 0x34);
            CALL(Screen_GetSize, &screen_width, &screen_height);
            left = (screen_width - client_width) >> 1;
            top = (screen_height - client_height) >> 1;
            rect[2] = client_width + left;
            rect[0] = left;
            rect[3] = client_height + top;
            rect[1] = top;
            CALL(Window_AdjustRect, self, rect, self + 0x10);
            WIN32(SetWindowPos, FIELD(uint32_t, self, 8), 0, left, top,
                     rect[2] - rect[0], rect[3] - rect[1], 4);
            WIN32(SetWindowLongA, FIELD(uint32_t, self, 8), 0xfffffff0, FIELD(uint32_t, self, 0x38));
            uint32_t menu = WIN32(GetMenu, FIELD(uint32_t, self, 8));
            WIN32(SetMenu, FIELD(uint32_t, self, 8), menu);
            WIN32(ShowWindow, FIELD(uint32_t, self, 8), 5);
            CALL(Input_InitIME);
            return;
        }
        WIN32(SetWindowLongA, FIELD(uint32_t, self, 8), 0xfffffff0, 0x80000000);
        uint32_t menu = WIN32(GetMenu, FIELD(uint32_t, self, 8));
        WIN32(SetMenu, FIELD(uint32_t, self, 8), menu);
        WIN32(ShowWindow, FIELD(uint32_t, self, 8), 5);
        CALL(IME_Disable);
    }
}
