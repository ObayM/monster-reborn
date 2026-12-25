#include "../decomp.h"

/* marks a one-time init flag and registers a callback */
GAME_FN(0x4909f0, CDECLCALL, uint32_t, SharedRef_StaticInitAudioFactory, (void)) {
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
