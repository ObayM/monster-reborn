#include "../decomp.h"

/* sets a one-time init flag, then calls the registration routine with function Static_DoNothing */
GAME_FN(0x47f940, CDECLCALL, uint32_t, MainWindow_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
