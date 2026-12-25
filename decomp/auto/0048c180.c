#include "../decomp.h"

/* sets a one-time flag, then passes callback Static_DoNothing to Exit_Register */
GAME_FN(0x48c180, CDECLCALL, uint32_t, TitleScreen_StaticInitExit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
