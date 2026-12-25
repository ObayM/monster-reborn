#include "../decomp.h"

/* marks a one-time init flag and registers a callback */
GAME_FN(0x4909f0, CDECLCALL, uint32_t, SharedRef_StaticInitAudioFactory, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
