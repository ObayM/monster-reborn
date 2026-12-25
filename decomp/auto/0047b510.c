#include "../decomp.h"

/* static initializer: registers Static_DoNothing as an atexit/onexit callback */
GAME_FN(0x47b510, CDECLCALL, uint32_t, Language_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_Static_DoNothing);
}
