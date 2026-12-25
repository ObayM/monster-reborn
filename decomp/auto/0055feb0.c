#include "../decomp.h"

/* sets the initialized bit of a guard byte, then registers a no-op exit callback */
GAME_FN(0x55feb0, CDECLCALL, uint32_t, Sound_StaticInit1, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
