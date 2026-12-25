#include "../decomp.h"

/* sets a one-time-init flag and registers a callback */
GAME_FN(0x494820, CDECLCALL, uint32_t, MusicPlayer_StaticInit1, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
