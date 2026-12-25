#include "../decomp.h"

GAME_FN(0x566570, CDECLCALL, uint32_t, KeyBindings_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
