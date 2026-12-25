#include "../decomp.h"

/* constructs the MusicLock singleton (a Lockable at a fixed address) */
GAME_FN(0x490910, CDECLCALL, uint32_t, MusicLock_Construct, (void)) {
    return CALL(Lockable_Construct, (void *)ADDR(MusicLock));
}
