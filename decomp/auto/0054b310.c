#include "../decomp.h"

/* sets a one-time init flag byte, then registers callback Static_DoNothing via Exit_Register */
GAME_FN(0x54b310, CDECLCALL, uint32_t, Mouse_StaticInit1, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
