#include "../decomp.h"

/* static initializer: constructs the MusicLock, then registers its exit handler */
GAME_FN(0x490900, CDECLCALL, uint32_t, MusicLock_StaticInit, (void)) {
    CALL(MusicLock_Construct);
    return CALL(MusicLock_RegisterExit);
}
