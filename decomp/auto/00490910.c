#include "../decomp.h"

/* tail-forwards to Lockable_Construct with `this` = MusicLock (a game singleton); no stack args */
GAME_FN(0x490910, CDECLCALL, uint32_t, MusicLock_Construct, (void)) {
    return CALL(Lockable_Construct, (void *)0x5f3458);
}
