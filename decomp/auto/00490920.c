#include "../decomp.h"

/* registers MusicLock_Destruct with the exit list */
GAME_FN(0x490920, CDECLCALL, uint32_t, MusicLock_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_MusicLock_Destruct);
}
