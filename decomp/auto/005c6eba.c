#include "../decomp.h"

/* the C library's terminate: runs the program's own handler if it set one, then aborts */
GAME_FN(0x5c6eba, CDECLCALL, uint32_t, terminate_5c6eba, (void)) {
    if (FIELD(uint32_t, CALL_CDECL(0x5c6db3), 0x60))
        CALL_CDECL(FIELD(uint32_t, CALL_CDECL(0x5c6db3), 0x60));
    return CALL_CDECL(0x5ccdfc);
}
