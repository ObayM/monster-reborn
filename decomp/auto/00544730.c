#include "../decomp.h"

/* forwards one stack argument to a thiscall method */
GAME_FN(0x544730, STDCALL, uint32_t, sub_544730, (uint32_t arg1, uint32_t arg2)) {
    return CALL(Window_ActivateIfTitleMatches, arg2, arg1);
}
