#include "../decomp.h"

/* one-time init: set the guard bit and register a no-op exit callback */
GAME_FN(0x54a370, CDECLCALL, uint32_t, Memory_StaticInit5, (void)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
