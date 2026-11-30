#include "../decomp.h"

/* thunk: registers the routine at 0x401e90 with the CRT (likely _atexit) */
GAME_FN(0x401e80, CDECLCALL, uint32_t, sub_401e80, (void)) {
    return CALL_CDECL(0x5c387c, 0x401e90);
}
