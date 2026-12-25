#include "../decomp.h"

/* marks a one-time initialization flag, then registers the callback at Static_DoNothing */
GAME_FN(0x44b8b0, CDECLCALL, uint32_t, Lan_StaticInitNames, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
