#include "../decomp.h"

/* forwards two arguments to the cdecl function at Parse_QuotedInt, returning its result */
GAME_FN(0x45aa70, STDCALL, uint32_t, sub_45aa70, (uint32_t a, uint32_t b)) {
    return CALL(Parse_QuotedInt, a, b);
}
