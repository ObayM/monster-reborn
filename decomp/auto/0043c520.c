#include "../decomp.h"

/* sets a one-time init flag at StaticInit_Guard and registers callback Static_DoNothing */
GAME_FN(0x43c520, CDECLCALL, uint32_t, Pile_StaticInit, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
