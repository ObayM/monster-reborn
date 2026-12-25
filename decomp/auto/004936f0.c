#include "../decomp.h"

/* nothing to construct, so just register a do-nothing callback and keep the guard flag */
GAME_FN(0x4936f0, CDECLCALL, uint32_t, WinApp_StaticInit3, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
