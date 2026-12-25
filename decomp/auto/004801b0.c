#include "../decomp.h"

/* registers a handler once via a game callback registration function */
GAME_FN(0x4801b0, CDECLCALL, uint32_t, NumberFont_StaticInit, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl & ~(uint8_t)1 | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
