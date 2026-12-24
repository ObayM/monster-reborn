#include "../decomp.h"

/* static initializer: registers 0x19 as an atexit/onexit callback */
GAME_FN(0x5c3c24, CDECLCALL, uint32_t, sub_5c3c24, (void)) {
    return CALL_CDECL(0x5c5f60, 0x19);
}
