#include "../decomp.h"

/* registers a handler with the game's function-registry system, guarding the one-time init flag */
GAME_FN(0x483120, CDECLCALL, uint32_t, SaveFile_StaticInit, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
