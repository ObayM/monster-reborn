#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x493720, CDECLCALL, uint32_t, WinApp_StaticInit4, (void)) {
    if (!(StaticInit_Guard & 1)) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
