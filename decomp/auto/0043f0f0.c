#include "../decomp.h"

/* sets an initialization flag once and registers a callback */
GAME_FN(0x43f0f0, CDECLCALL, uint32_t, OkDialog_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
