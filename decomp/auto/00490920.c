#include "../decomp.h"

/* registers a callback function pointer by passing it to Exit_Register */
GAME_FN(0x490920, CDECLCALL, uint32_t, MusicLock_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_MusicLock_Destruct);
}
