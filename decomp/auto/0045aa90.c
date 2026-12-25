#include "../decomp.h"

/* thunk that forwards two stack arguments to Parse_QuotedColor (cdecl) */
GAME_FN(0x45aa90, STDCALL, uint32_t, TextLayout_ParseQuotedColor, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Parse_QuotedColor, param_1, param_2);
}
