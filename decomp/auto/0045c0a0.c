#include "../decomp.h"

/* one-time initialization that registers the callback at Static_DoNothing */
GAME_FN(0x45c0a0, CDECLCALL, uint32_t, Hand_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
