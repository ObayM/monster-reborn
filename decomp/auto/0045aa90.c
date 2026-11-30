#include "../decomp.h"

/* thunk that forwards two stack arguments to 0x560620 (cdecl) */
GAME_FN(0x45aa90, STDCALL, uint32_t, sub_45aa90, (uint32_t param_1, uint32_t param_2)) {
    return CALL_CDECL(0x560620, param_1, param_2);
}
