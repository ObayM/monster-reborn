#include "../decomp.h"

/* static initializer: sets the guard once and registers the empty cleanup with atexit */
GAME_FN(0x566570, CDECLCALL, uint32_t, KeyBindings_StaticInit, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
