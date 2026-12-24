#include "../decomp.h"

/* window procedure: handles WM_DESTROY and WM_CLOSE */
GAME_FN(0x493e80, THISCALL, uint32_t, WindowProc_493e80,
        (uint8_t *self, uint32_t hwnd, uint32_t msg, uint32_t wParam, uint32_t lParam)) {
    if (msg == 2) {
        if ((uint32_t)(uintptr_t)self == GAME_VAR(uint32_t, 0x5f3474)) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da2bc), 0);
        }
    } else if (msg == 0x10) {
        if (*(uint8_t *)(self + 0x86) == 0) {
            uint32_t vtbl = *(uint32_t *)self;
            uint32_t result = CALL_THIS(*(uint32_t *)(vtbl + 0x20), self);
            if (result != 0) {
                return 1;
            }
        }
        {
            uint32_t vtbl2 = *(uint32_t *)(self + 4);
            CALL_THIS(*(uint32_t *)(vtbl2 + 0x18), self + 4);
        }
        return 1;
    }
    return 0;
}
