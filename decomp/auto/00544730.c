#include "../decomp.h"

/* forwards one stack argument to a thiscall method */
GAME_FN(0x544730, STDCALL, uint32_t, WindowFinder_OnWindow, (uint32_t hwnd, uint32_t self)) {
    return CALL(WindowFinder_ActivateIfSameExe, self, hwnd);
}
