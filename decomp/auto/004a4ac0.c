#include "../decomp.h"

/* sets a "registered" flag byte and registers a callback via Exit_Register */
GAME_FN(0x4a4ac0, CDECLCALL, uint32_t, Canvas_StaticInit7, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
