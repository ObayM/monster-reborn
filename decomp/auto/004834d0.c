#include "../decomp.h"

/* sets a one-time flag and registers callback Static_DoNothing */
GAME_FN(0x4834d0, CDECLCALL, uint32_t, SaveFile_StaticInitExit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        flags |= 1;
        StaticInit_Guard = flags;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
