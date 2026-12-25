#include "../decomp.h"

/* a second static initializer doing the same as KeyBindings_StaticInit */
GAME_FN(0x5665a0, CDECLCALL, uint32_t, KeyBindings_StaticInit2, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
