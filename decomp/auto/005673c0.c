#include "../decomp.h"

/* window message dispatcher: runs each registered handler under a lock, falls back to CallWindowProcA/DefWindowProcA */
GAME_FN(0x5673c0, THISCALL, uint32_t, WndProcDispatch_5673c0, (uint8_t *self, uint32_t hwnd, uint32_t msg, uint32_t wparam, uint32_t lparam, uint32_t prevProc)) {
    uint8_t *cs = self + 0xc;
    uint32_t *node;
    uint32_t ret;

    CALL(CriticalSection_Enter, cs);
    node = (uint32_t *)FIELD(uint32_t, FIELD(uint32_t *, self, 4), 0);
    if (node != FIELD(uint32_t *, self, 4)) {
        do {
            uint32_t obj = node[2];
            uint32_t fn = FIELD(uint32_t, FIELD(uint32_t *, obj, 0), 0);
            ret = CALL_THIS(fn, obj, hwnd, msg, wparam, lparam);
            if (ret != 0) {
                CALL(CriticalSection_Leave, cs);
                return ret;
            }
            node = (uint32_t *)node[0];
        } while (node != FIELD(uint32_t *, self, 4));
    }
    CALL(CriticalSection_Leave, cs);
    if (prevProc != 0) {
        return CALL_STD(GAME_VAR(uint32_t, 0x5da2b0), prevProc, hwnd, msg, wparam, lparam);
    }
    return CALL_STD(GAME_VAR(uint32_t, 0x5da2c4), hwnd, msg, wparam, lparam);
}
