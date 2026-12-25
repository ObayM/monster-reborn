#include "../decomp.h"

/* one-time registration that passes callback Static_DoNothing to Exit_Register */
GAME_FN(0x494140, CDECLCALL, uint32_t, ThreadTable_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
