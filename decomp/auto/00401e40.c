#include "../decomp.h"

/* registers the function at 0x401e50 with the engine (static initializer shim) */
GAME_FN(0x401e40, CDECLCALL, uint32_t, sub_401e40, (void)) {
    return CALL_CDECL(0x5c387c, (void *)0x401e50);
}
