#include "../decomp.h"

/* calls an initializer, then tail-calls its continuation and returns its result */
GAME_FN(0x490900, CDECLCALL, uint32_t, MusicLock_StaticInit, (void)) {
    CALL(MusicLock_Construct);
    return CALL(MusicLock_RegisterExit);
}
