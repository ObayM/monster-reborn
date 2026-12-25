#include "../decomp.h"

/* sets a one-time init flag at StaticInit_Guard and registers callback Static_DoNothing */
GAME_FN(0x43c520, CDECLCALL, uint32_t, Pile_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
