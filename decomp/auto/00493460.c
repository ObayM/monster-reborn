#include "../decomp.h"

/* sets a one-time flag byte and registers a callback */
GAME_FN(0x493460, CDECLCALL, uint32_t, Mp3File_StaticInit, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = (uint8_t)(v | 1);
    }
    return CALL(Exit_Register, (uint32_t)AT_Static_DoNothing);
}
