#include "../decomp.h"

/* one-shot initializer that invokes Lockable_Destruct on the global object at MusicLock */
GAME_FN(0x490930, CDECLCALL, void, MusicLock_Destruct, (void)) {
    uint8_t guard = MusicLock_Destroyed;
    if ((guard & 1) == 0) {
        MusicLock_Destroyed = (uint8_t)(guard | 1);
        CALL(Lockable_Destruct, (void *)0x5f3458);
    }
}
