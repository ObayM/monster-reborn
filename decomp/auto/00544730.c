#include "../decomp.h"

/* forwards one stack argument to a thiscall method */
GAME_FN(0x544730, STDCALL, uint32_t, WindowFinder_OnWindow, (uint32_t arg1, uint32_t arg2)) {
    return CALL(WindowFinder_ActivateIfSameExe, arg2, arg1);
}
