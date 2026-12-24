#include "../decomp.h"

/* static initializer: registers 0x2 as an atexit/onexit callback */
GAME_FN(0x5cd4ee, CDECLCALL, uint32_t, sub_5cd4ee, (void)) {
    return CALL_CDECL(0x5c5f60, 0x2);
}
