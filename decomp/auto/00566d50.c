#include "../decomp.h"

/* the parts of the window object this function touches */
typedef struct WindowState {
    uint8_t unknown_00[0x08];
    uint32_t hwnd;              /* 0x08 */
    uint8_t is_fullscreen;      /* 0x0c  the style the window has now */
    uint8_t unknown_0d[0x23];
    int32_t client_width;       /* 0x30 */
    int32_t client_height;      /* 0x34 */
    uint32_t windowed_style;    /* 0x38  GWL_STYLE for the windowed mode */
    uint8_t unknown_3c[0x2b];
    uint8_t mode_changed;       /* 0x67 */
} WindowState;

/* Switches the window between fullscreen and windowed style when the global mode flag changed (or the dirty flag at +0x67 is set) */
GAME_FN(0x566d50, THISCALL, void, Window_UpdateMode, (WindowState *self)) {
    uint8_t fullscreen = Window_Fullscreen;
    if (self->is_fullscreen != fullscreen || self->mode_changed != 0) {
        self->is_fullscreen = fullscreen;
        self->mode_changed = 0;
        if (fullscreen == 0) {
            int32_t screen_width, screen_height;
            int32_t rect[4];
            int32_t left, top;
            int32_t client_width = self->client_width;
            int32_t client_height = self->client_height;
            CALL(Screen_GetSize, &screen_width, &screen_height);
            left = (screen_width - client_width) >> 1;
            top = (screen_height - client_height) >> 1;
            rect[2] = client_width + left;
            rect[0] = left;
            rect[3] = client_height + top;
            rect[1] = top;
            CALL(Window_AdjustRect, self, rect, (uint8_t *)self + 0x10);
            WIN32(SetWindowPos, self->hwnd, 0, left, top,
                     rect[2] - rect[0], rect[3] - rect[1], 4);
            WIN32(SetWindowLongA, self->hwnd, 0xfffffff0, self->windowed_style);
            uint32_t menu = WIN32(GetMenu, self->hwnd);
            WIN32(SetMenu, self->hwnd, menu);
            WIN32(ShowWindow, self->hwnd, 5);
            CALL(Input_InitIME);
            return;
        }
        WIN32(SetWindowLongA, self->hwnd, 0xfffffff0, 0x80000000);
        uint32_t menu = WIN32(GetMenu, self->hwnd);
        WIN32(SetMenu, self->hwnd, menu);
        WIN32(ShowWindow, self->hwnd, 5);
        CALL(IME_Disable);
    }
}
