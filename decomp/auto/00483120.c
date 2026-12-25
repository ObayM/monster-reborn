#include "../decomp.h"

/* one-time init for the save-file code: sets the guard and registers a do-nothing exit handler */
GAME_FN(0x483120, CDECLCALL, uint32_t, SaveFile_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
