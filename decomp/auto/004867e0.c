#include "../decomp.h"

/* static initializer: registers 0x4481f0 as an atexit/onexit callback */
GAME_FN(0x4867e0, CDECLCALL, uint32_t, sub_4867e0, (void)) {
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
