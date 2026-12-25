#include "../decomp.h"

/* static initializer: registers Static_DoNothing as an atexit/onexit callback */
GAME_FN(0x461470, CDECLCALL, uint32_t, Panel_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_Static_DoNothing);
}
