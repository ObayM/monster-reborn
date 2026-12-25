#include "../decomp.h"

/* forwards two arguments to the cdecl function at Parse_QuotedInt, returning its result */
GAME_FN(0x45aa70, STDCALL, uint32_t, TextLayout_ParseQuotedInt, (uint32_t a, uint32_t b)) {
    return CALL(Parse_QuotedInt, a, b);
}
