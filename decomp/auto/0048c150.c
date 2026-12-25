#include "../decomp.h"

/* the file's static init: sets the guard once and registers a do-nothing exit callback */
GAME_FN(0x48c150, CDECLCALL, uint32_t, TitleScreen_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
