#include "../decomp.h"

/* static initializer: registers 0x2 as an atexit/onexit callback */
GAME_FN(0x5cd4ee, CDECLCALL, uint32_t, Crt_FloatNotLoaded, (void)) {
    return CALL(Crt_FatalExit, 0x2);
}
