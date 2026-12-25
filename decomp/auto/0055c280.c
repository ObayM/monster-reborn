#include "../decomp.h"

/* sets bit 0 of a global init flag and registers callback Static_DoNothing */
GAME_FN(0x55c280, CDECLCALL, uint32_t, Slide_StaticInit2, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
