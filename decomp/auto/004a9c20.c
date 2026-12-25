#include "../decomp.h"

/* registers the function at Surface_DestructRegistry as an atexit-style callback */
GAME_FN(0x4a9c20, CDECLCALL, uint32_t, Surface_RegisterRegistryExit, (void)) {
    return CALL(Exit_Register, AT_Surface_DestructRegistry);
}
