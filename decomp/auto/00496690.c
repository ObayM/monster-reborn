#include "../decomp.h"

/* sets a one-time init flag, then registers a callback */
GAME_FN(0x496690, CDECLCALL, uint32_t, WinApp_StaticInitMain1, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
