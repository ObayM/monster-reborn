#include "../decomp.h"

/* static-init guard: marks flag byte StaticInit_Guard as initialized, then registers callback Static_DoNothing */
GAME_FN(0x47c2c0, CDECLCALL, uint32_t, LifeDisplay_StaticInit, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
