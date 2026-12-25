#include "../decomp.h"

/* Sets a one-time initialization flag and registers a callback routine */
GAME_FN(0x488570, CDECLCALL, uint32_t, Dialog_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
