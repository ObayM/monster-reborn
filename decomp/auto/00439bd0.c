#include "../decomp.h"

/* registers a callback once, guarded by a one-time flag */
GAME_FN(0x439bd0, CDECLCALL, uint32_t, Codec_StaticInit, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
