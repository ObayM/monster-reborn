#include "../decomp.h"

/* the part of the window object this handler touches */
typedef struct WindowState {
    uint8_t before_handle[8];
    uint32_t hwnd;                  /* 0x08 */
    uint8_t before_flag[0x60];
    uint8_t is_active;              /* 0x6c */
} WindowState;

/* a default handler for a few window messages, keeping only a flag and the window handle */
GAME_FN(0x567160, THISCALL, uint32_t, Window_OnMessage,
        (uint8_t *self, uint32_t hwndArg, uint32_t msg, uint32_t wparam, uint32_t unused4)) {
    WindowState *window = (WindowState *)self;

    if (msg == 2) {                                 /* WM_DESTROY */
        WIN32(ShowWindow, window->hwnd, 0);
        WIN32(SetWindowLongA, window->hwnd, 0xfffffff0, 0x80000000);    /* GWL_STYLE */
        WIN32(SetWindowPos, hwndArg, 0xfffffffe, 0, 0, 0, 0, 3);    /* HWND_BOTTOM, SWP_NOSIZE|SWP_NOMOVE */
    } else if (msg == 5) {                          /* WM_SIZE */
        if (wparam == 0)
            window->is_active = 0;
        else if (wparam == 1)
            window->is_active = 1;
    } else if (msg == 0x1c) {                       /* WM_ACTIVATEAPP */
        if (wparam != 0)
            window->is_active = 0;
    } else if (msg == 0x82) {                       /* WM_NCDESTROY */
        window->hwnd = 0;
    }
    return 0;
}
