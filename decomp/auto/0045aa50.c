#include "../decomp.h"

/* forwards two arguments to a cdecl helper */
GAME_FN(0x45aa50, STDCALL, uint32_t, sub_45aa50, (uint32_t param_1, uint32_t param_2)) {
    return CALL(StrMatchAdvance_560460, param_1, param_2);
}
