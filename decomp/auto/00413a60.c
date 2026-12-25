#include "../decomp.h"

/* one-time init: sets the guard flag and registers the empty exit handler */
GAME_FN(0x413a60, CDECLCALL, uint32_t, AttackDisplay_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
