#include "../decomp.h"

/* the guard byte of a one-time initialisation that registers nothing but the exit stub */
GAME_FN(0x4c75d0, CDECLCALL, uint32_t, Pixel_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
