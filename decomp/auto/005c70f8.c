#include "../decomp.h"

/* forwards a 0xd argument to FUN_005c646e */
GAME_FN(0x5c70f8, CDECLCALL, uint32_t, sub_5c70f8, (void)) {
    return CALL(CrtLock_5c646e, 0xd);
}
