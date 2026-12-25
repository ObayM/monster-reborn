#include "../decomp.h"

/* a default handler for a few window messages, keeping only a flag and the window handle */
GAME_FN(0x567160, THISCALL, uint32_t, Window_OnMessage,
        (uint8_t *self, uint32_t hwndArg, uint32_t msg, uint32_t wparam, uint32_t unused4)) {
    if (msg == 2) {                                 /* WM_DESTROY */
        WIN32(ShowWindow, FIELD(uint32_t, self, 0x08), 0);
        WIN32(SetWindowLongA, FIELD(uint32_t, self, 0x08), 0xfffffff0u, 0x80000000u);   /* GWL_STYLE */
        WIN32(SetWindowPos, hwndArg, 0xfffffffeu, 0, 0, 0, 0, 3);   /* HWND_BOTTOM, SWP_NOSIZE|SWP_NOMOVE */
    } else if (msg == 5) {                          /* WM_SIZE */
        if (wparam == 0)
            FIELD(uint8_t, self, 0x6c) = 0;
        else if (wparam == 1)
            FIELD(uint8_t, self, 0x6c) = 1;
    } else if (msg == 0x1c) {                       /* WM_ACTIVATEAPP */
        if (wparam != 0)
            FIELD(uint8_t, self, 0x6c) = 0;
    } else if (msg == 0x82) {                       /* WM_NCDESTROY */
        FIELD(uint32_t, self, 0x08) = 0;
    }
    return 0;
}
