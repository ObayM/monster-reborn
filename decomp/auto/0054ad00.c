#include "../decomp.h"

/* Sets a one-time init flag and registers a callback via a cdecl call. */
GAME_FN(0x54ad00, CDECLCALL, uint32_t, Tree_StaticInit1, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
