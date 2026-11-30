#include "../decomp.h"

/* forwards a 0xd argument to FUN_005c646e */
GAME_FN(0x5c70f8, CDECLCALL, void, sub_5c70f8, (void)) {
    CALL_CDECL(0x5c646e, 0xd);
}
