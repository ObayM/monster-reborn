#include "../decomp.h"

/* one-shot: destroys the MusicLock singleton only the first time this runs */
GAME_FN(0x490930, CDECLCALL, void, MusicLock_Destruct, (void)) {
    if (!(MusicLock_Destroyed & 1)) {
        MusicLock_Destroyed |= 1;
        CALL(Lockable_Destruct, (void *)ADDR(MusicLock));
    }
}
