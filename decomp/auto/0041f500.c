#include "../decomp.h"

/* sets a one-time flag and registers the handler at Static_DoNothing */
GAME_FN(0x41f500, CDECLCALL, uint32_t, ChainMark_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
