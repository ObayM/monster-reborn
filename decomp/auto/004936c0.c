#include "../decomp.h"

/* sets a one-time flag, then passes callback Static_DoNothing to Exit_Register */
GAME_FN(0x4936c0, CDECLCALL, uint32_t, WinApp_StaticInit2, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
