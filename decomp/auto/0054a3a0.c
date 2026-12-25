#include "../decomp.h"

/* one-time init: set the guard bit and register a no-op exit callback */
GAME_FN(0x54a3a0, THISCALL, uint32_t, Memory_StaticInit6, (void *self)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
