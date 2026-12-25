#include "../decomp.h"

GAME_FN(0x5665a0, CDECLCALL, uint32_t, KeyBindings_StaticInit2, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = v | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
