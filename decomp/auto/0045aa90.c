#include "../decomp.h"

/* thunk that forwards two stack arguments to ParseQuotedHexColor_560620 (cdecl) */
GAME_FN(0x45aa90, STDCALL, uint32_t, sub_45aa90, (uint32_t param_1, uint32_t param_2)) {
    return CALL(ParseQuotedHexColor_560620, param_1, param_2);
}
