#include "../decomp.h"

/* registers a callback pointer Com_DestructLock with the game's registration routine */
GAME_FN(0x4954f0, CDECLCALL, uint32_t, Com_RegisterLockExit, (void)) {
    return CALL(Exit_Register, AT_Com_DestructLock);
}
