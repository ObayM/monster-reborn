#include "../decomp.h"

/* sets a one-time init flag then registers a function pointer for later teardown/cleanup */
GAME_FN(0x54b340, CDECLCALL, uint32_t, Mouse_StaticInit2, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = v | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
