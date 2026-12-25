#include "../decomp.h"

/* initializes a one-time guard flag, then registers a callback */
GAME_FN(0x493750, CDECLCALL, uint32_t, WinApp_StaticInit5, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
