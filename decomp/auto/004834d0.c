#include "../decomp.h"

/* Sets a one-time flag and registers callback Static_DoNothing. */
GAME_FN(0x4834d0, CDECLCALL, uint32_t, SaveFile_StaticInitExit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
