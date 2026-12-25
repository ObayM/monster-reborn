#include "../decomp.h"

/* forwards a 0xd argument to FUN_005c646e */
GAME_FN(0x5c70f8, CDECLCALL, uint32_t, Crt_LockExit, (void)) {
    return CALL(Crt_Lock, 0xd);
}
