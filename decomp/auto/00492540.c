#include "../decomp.h"

/* marks a one-time init flag, then registers the callback Static_DoNothing */
GAME_FN(0x492540, CDECLCALL, uint32_t, WavFile_StaticInit, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
