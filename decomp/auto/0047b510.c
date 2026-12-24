#include "../decomp.h"

/* static initializer: registers 0x4481f0 as an atexit/onexit callback */
GAME_FN(0x47b510, CDECLCALL, uint32_t, sub_47b510, (void)) {
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
