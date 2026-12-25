#include "../decomp.h"

/* marks the one-time init as done and registers the do-nothing exit callback */
GAME_FN(0x404430, CDECLCALL, uint32_t, Command_StaticInit, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
