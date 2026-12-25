#include "../decomp.h"

/* forwards two arguments to the cdecl function at ParseQuotedInt_560500, returning its result */
GAME_FN(0x45aa70, STDCALL, uint32_t, sub_45aa70, (uint32_t a, uint32_t b)) {
    return CALL(ParseQuotedInt_560500, a, b);
}
