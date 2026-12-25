#include "../decomp.h"

/* sets the initialized bit of a guard byte, then registers a no-op exit callback */
GAME_FN(0x55fee0, CDECLCALL, uint32_t, Sound_StaticInit2, (void)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
