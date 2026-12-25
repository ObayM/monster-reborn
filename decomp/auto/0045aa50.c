#include "../decomp.h"

/* forwards two arguments to a cdecl helper */
GAME_FN(0x45aa50, STDCALL, uint32_t, TextLayout_MatchTag, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Parse_Match, param_1, param_2);
}
