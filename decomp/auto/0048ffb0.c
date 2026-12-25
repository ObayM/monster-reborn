#include "../decomp.h"

/* nothing to construct or destruct here, just marks the module initialised */
GAME_FN(0x48ffb0, CDECLCALL, uint32_t, StreamBuffer_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
