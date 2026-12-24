#include "../decomp.h"

/* registers the function pointer 0x401e10 via the runtime routine at 0x5c387c (likely an atexit/init hook) */
GAME_FN(0x401e00, CDECLCALL, uint32_t, sub_401e00, (void)) {
    return CALL_CDECL(0x5c387c, 0x401e10);
}
