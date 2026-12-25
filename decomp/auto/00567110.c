#include "../decomp.h"

/* window proc: dispatches to the object stored in GWL_USERDATA, else DefWindowProcA */
GAME_FN(0x567110, STDCALL, uint32_t, WndProc_Dispatch, (uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam)) {
    uint32_t obj = CALL_STD(GAME_VAR(uint32_t, 0x5da2c0), hwnd, (uint32_t)-0x15);
    if (obj != 0) {
        return CALL(WindowHandlers_Dispatch, obj + 0x3c, hwnd, msg, wparam, lparam, FIELD(uint32_t, obj, 0x68));
    }
    return CALL_STD(GAME_VAR(uint32_t, 0x5da2c4), hwnd, msg, wparam, lparam);
}
