#include "../decomp.h"

/* sets a one-time-init flag and registers a callback */
GAME_FN(0x494820, CDECLCALL, uint32_t, MusicPlayer_StaticInit1, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
