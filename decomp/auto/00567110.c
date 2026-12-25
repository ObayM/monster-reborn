#include "../decomp.h"

/* window proc: dispatches to the object stored in GWL_USERDATA, else DefWindowProcA */
GAME_FN(0x567110, STDCALL, uint32_t, WndProc_Dispatch, (uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam)) {
    uint32_t obj = WIN32(GetWindowLongA, hwnd, (uint32_t)-0x15);   /* GWL_USERDATA */
    if (obj != 0) {
        return CALL(WindowHandlers_Dispatch, obj + 0x3c, hwnd, msg, wparam, lparam, FIELD(uint32_t, obj, 0x68));
    }
    return WIN32(DefWindowProcA, hwnd, msg, wparam, lparam);
}
